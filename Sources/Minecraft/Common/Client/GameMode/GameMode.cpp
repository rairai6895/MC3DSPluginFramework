#include "GameMode.hpp"
#include "../../Network/Packet/PlayerActionPacket.hpp"
#include "Minecraft/Common/Network/LoopbackPacketSender.hpp"
#include "Minecraft/Common/Network/Packet/RemoveBlockPacket.hpp"
#include "Minecraft/Common/Platform/time.hpp"
#include "Minecraft/Common/World/Entity/Player/Player.hpp"
#include "Minecraft/Common/World/Level/Block/Block.hpp"
#include "Minecraft/Common/World/Level/BlockSource.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"

namespace MC3DSPluginFramework
{

    // FUN_0x64FEFC
    // +0x8
    bool GameMode::startDestroyBlock(Player &player, const BlockPos &pos, BlockFace face, bool *destroyedBlock)
    {
        ItemInstance &item    = player.getSupplies().getSelectedItem();
        bool          allowed = player.getRegion().checkBlockDestroyPermissions(player, pos, item, *(bool *)0x9892F8);
        *destroyedBlock       = false;

        if (!allowed)
        {
            if (player.getLevel().isClientSide() && *(bool *)0x9892F8)
                mLoopbackPacketSender->send(PlayerActionPacket(player.getRuntimeID(), 0x11, pos, face));

            return false;
        }

        if (player.isCreative())
        {
            if (!_creativeDestroyBlock(player, pos, face))
                return false;

            *destroyedBlock  = true;
            mNextDestroyTime = Clock::now() + mDestroyDelay;
            return true;
        }

        mLevel->extinguishFire(player.getRegion(), pos, face);
        BlockID id = player.getRegion().getBlockId(pos);

        if (id != 0 && mDestroyProgress == 0.0f)
        {
            if (!Block::mBlocks[id]->vFunc0x110(&player, pos))
                return false;

            if (player.getLevel().isClientSide())
            {
                mLoopbackPacketSender->send(PlayerActionPacket(player.getRuntimeID(), 0, pos, face));
            }
            else
            {
                float rate = getDestroyRate(player, player.getRegion().getBlock(pos));
                mLevel->broadcastLevelEvent(3600, Vec3<float>(pos), (int)std::floor(rate * 65535.0f), nullptr);
            }
        }

        mLastDestroyTime = getRawTimeS();

        if (id != 0 && player.getDestroyProgress(*Block::mBlocks[id]) >= 1.0f && destroyBlock(player, pos, face))
        {
            mNextDestroyTime = Clock::now() + mDestroyDelay;
            *destroyedBlock  = true;
            return false;
        }

        return true;
    }

    // FUN_0x64F830
    // +0xC
    bool GameMode::destroyBlock(Player &player, const BlockPos &pos, BlockFace face)
    {
        BlockData data  = player.getRegion().getBlockAndData(pos);
        Block    *block = Block::mBlocks[data.id];

        // 即時建築できないプレイヤーは壊せないブロック
        if (!player.canInstantBuild() && block->isType(Block::mBlocks[(u8)BlockId::command_block]) || block->isType(Block::mBlocks[(u8)BlockId::chain_command_block]) || block->isType(Block::mBlocks[(u8)BlockId::repeating_command_block]))
        {
            return false;
        }

        if (player.isCreative())
        {
            ItemInstance &item = player.getCarriedItem();
            if (item && !item.mItem->canDestroyInCreative())    // 剣等ではfalse
                return false;

            return _destroyBlockInternal(player, pos, face);
        }

        bool destroyed  = _destroyBlockInternal(player, pos, face);
        bool canHarvest = player.canDestroy(*block);

        ItemInstance item(player.getSelectedItem());

        if (item)
        {
            item.mineBlock(data.id, pos.x, pos.y, pos.z, &player);    // 耐久消費

            if (item)
            {
                player.setSelectedItem(item);
            }
            else
            {
                PlayerInventoryProxy &supplies = player.getSupplies();
                SelectedSlot          selected = supplies.getSelectedSlot();
                supplies.removeItem(selected.mIndex, selected.mId);
            }
        }

        if (destroyed && canHarvest)
            block->playerDestroy(player, pos, data.data);

        return destroyed;
    }

    // FUN_0x64FDF0
    // +0x14
    void GameMode::stopDestroyBlock(Player &player)
    {
        if (player.isCreative())
            return;

        if (player.getLevel().isClientSide())
            mLoopbackPacketSender->send(PlayerActionPacket(player.getRuntimeID(), PlayerActionPacket::Action::AbortBreak, mDestroyBlockPos, BlockFace::Bottom));
        else
            mLevel->broadcastLevelEvent(3601 /* StopBlockCracking */, Vec3<float>(mDestroyBlockPos), 0, nullptr);

        mDestroyProgress = 0.f;
        mNextDestroyTime = {};
    }

    // FUN_0x64FC44
    // +0x18
    void GameMode::startBuildBlock(Player &player, const BlockPos &pos, BlockFace face)
    {
        this->buildBlock(player, pos, face);
        mNextBuildTime = Clock::now() + mBuildDelay;
    }

    // FUN_0x6502BC
    // +0x20
    void GameMode::continueBuildBlock(Player &player, const BlockPos &pos, BlockFace face)
    {
        Clock::time_point now = Clock::now();

        if (now > mNextBuildTime)
        {
            mNextBuildTime = Clock::now() + mBuildDelay;    // 200ms
            buildBlock(player, pos, face);
        }
    }

    // FUN_0x64FC40
    // +0x24
    void GameMode::stopBuildBlock()
    {
        return;
    }

    // FUN_0x650B5C
    // +0x28
    void GameMode::tick()
    {
        mPrevDestroyProgress = mDestroyProgress;
    }

    // FUN_0x64FAC0
    // +0x2C
    float GameMode::getPickRange(Player *player, int *controltype, bool isVR)
    {
        if (mInfiniteRange)
            return 1000.f;

        if (!isVR)
        {
            if (*controltype == 1)
                return 5.7f;

            if (*controltype == 3)
                return 5.6f;

            if (!player)
                return 12.f;

            return player->isCreative() ? 12.f : 6.7f;
        }

        if (!player)
            return 12.0f;

        return player->isCreative() ? 12.f : 7.f;
    }

    // FUN_0x650B68
    // +0x3C
    void GameMode::attack(Player &player, Entity &target)
    {
        if (mLevel->getAdventureSettings().mNoPvM && target.hasCategory(EntityCategory::Mob))
            return;

        player.attack(*reinterpret_cast<Mob *>(&target));
    }

    // FUN_0x64FB70
    // +0x44
    void GameMode::setTrialMode(bool set)
    {
        return;
    }

    // FUN_0x65080C
    bool GameMode::_creativeDestroyBlock(Player &player, const BlockPos &pos, BlockFace face)
    {
        if (mLevel->extinguishFire(player.getRegion(), pos, face))
        {
            if (player.getLevel().isClientSide())
                mLoopbackPacketSender->send(PlayerActionPacket(player.getRuntimeID(), PlayerActionPacket::Action::StartBreak, pos, face));

            return true;
        }

        return destroyBlock(player, pos, face);
    }

    // FUN_0x650908
    bool GameMode::_destroyBlockInternal(Player &player, const BlockPos &pos, BlockFace face)
    {
        BlockSource &region = player.getRegion();
        Block       &block  = region.getBlock(pos);

        if (block.isType(Block::mBlocks[(u8)BlockId::air]))
            return false;

        BlockData before = region.getBlockAndData(pos);
        bool      result = block.setPlacedBlockState(&player, pos, before.data);
        BlockData after  = region.getBlockAndData(pos);

        if (result && before != after)
        {
            mLevel->sendLevelEventPacket(region, 2001, pos.center(), before.id | (before.data << 8), nullptr);

            MinecraftEventing::fireEventBlockBroken(&player, before, 0);
            mLoopbackPacketSender->send(PlayerActionPacket(player.getRuntimeID(), PlayerActionPacket::Action::StopBreak, BlockPos(0, 0, 0), BlockFace::Bottom));
            mLoopbackPacketSender->send(RemoveBlockPacket(pos));
        }

        return result;
    }

    float GameMode::getDestroyRate(Player &player, const Block &block)
    {
        float rate = player.getDestroyProgress(block);

        if (player.hasEffect(*Effect::haste))
        {
            int level = player.getEffectInstance(*Effect::haste)->getAmplifier() + 1;
            rate *= std::pow(1.2f, (float)level);
        }

        if (player.hasEffect(*Effect::mining_fatigue))
        {
            int level = player.getEffectInstance(*Effect::mining_fatigue)->getAmplifier() + 1;
            rate *= std::pow(0.7f, (float)level);
        }

        return rate;
    }

}    // namespace MC3DSPluginFramework