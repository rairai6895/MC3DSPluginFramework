#include "BlockSource.hpp"
#include "Block/Block.hpp"
#include "Chunk/ChunkSource.hpp"
#include "Chunk/LevelChunk.hpp"
#include "Level.hpp"
#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/Common/Thread.hpp"
#include <algorithm>

namespace MC3DSPluginFramework
{
    // FUN_0x69DF9C
    Level &BlockSource::getLevel() const
    {
        ASSERT_MAIN_THREAD;
        ASSERT(mPublicSource, "Cannot get the level on a temporary tileSource");
        return mLevel;
    }

    // FUN_0x69DE2C
    Dimension &BlockSource::getDimension() const
    {
        ASSERT_MAIN_THREAD;
        ASSERT(mPublicSource, "Cannot get the dimension on a temporary tileSource");
        return mDimension;
    }

    // FUN_0x69DF64
    int BlockSource::getDimensionId() const
    {
        return mDimension.getId();
    }

    // FUN_0x175770
    void *BlockSource::getTickQueue(const BlockPos &pos)
    {
        if (mTickQueue)
            return mTickQueue;

        LevelChunk *lc = getLevelChunk(ChunkPos(pos));

        if (!lc)
        {
            ASSERT_FALSE("This shouldn't happen, ticking an unloaded tile");
            return nullptr;
        }

        return lc->getTickQueue();
    }

    // FUN_0x17AB3C
    LevelChunk *BlockSource::getLevelChunk(const ChunkPos &pos)
    {
        if (mLastAccessChunk && mLastAccessChunk->getChunkPos() == pos)
            return mLastAccessChunk;

        LevelChunk *lc = mAllowUnpopulatedChunks ? mChunkSource.getGeneratedChunk(pos) : mChunkSource.getAvailableChunk(pos);

        if (lc)
            mLastAccessChunk = lc;

        return lc;
    }

    // FUN_0x174964
    LevelChunk *BlockSource::getLevelChunk(const BlockPos &pos)
    {
        return getLevelChunk(ChunkPos(pos));
    }

    void BlockSource::addListener(BlockSourceListener *listener)
    {
        reinterpret_cast<void (*)(BlockSource *, BlockSourceListener *)>(0x17498C)(this, listener);
    }

    // FUN_0x176594
    void BlockSource::removeListener(BlockSourceListener *listener)
    {
        mListeners.erase(std::remove(mListeners.begin(), mListeners.end(), listener));
    }

    void BlockSource::neighborChanged(const BlockPos &pos)
    {
        reinterpret_cast<void (*)(BlockSource *, const BlockPos &)>(0x17699C)(this, pos);
    }

    // FUN_0x177C24
    void BlockSource::updateNeighborsAt(const BlockPos &pos)
    {
        neighborChanged(BlockPos(pos.x - 1, pos.y, pos.z));
        neighborChanged(BlockPos(pos.x + 1, pos.y, pos.z));
        neighborChanged(BlockPos(pos.x, pos.y, pos.z + 1));
        neighborChanged(BlockPos(pos.x, pos.y, pos.z - 1));
        neighborChanged(BlockPos(pos.x, pos.y + 1, pos.z));
        neighborChanged(BlockPos(pos.x, pos.y - 1, pos.z));
    }

    // FUN_0x1771DC
    void BlockSource::fireBlockChanged(const BlockPos &pos, BlockData block, BlockData prev, char updateFlags, Entity *changer)
    {
        ASSERT_MAIN_THREAD;

        for (auto listener : mListeners)
            listener->onBlockChanged(*this, pos, block, prev, updateFlags, changer);
    }

    // FUN_0x175C44
    void BlockSource::blockChanged(const BlockPos &pos, BlockData block, BlockData prev, char updateFlags, Entity *changer)
    {
        if (updateFlags & 1)
            updateNeighborsAt(pos);

        if (((getBlockAndData(pos) != prev) || (updateFlags & 16)) && (updateFlags & 2) && (!mLevel.isClientSide() || !(updateFlags & 4)))
            fireBlockChanged(pos, block, prev, updateFlags, changer);
    }

    void BlockSource::fireBlockEvent(int x, int y, int z, int p4, int p5)
    {
        ASSERT_MAIN_THREAD;

        for (auto &listener : mListeners)
            listener->onBlockEvent(*this, x, y, z, p4, p5);
    }

    // FUN_0x174140
    void BlockSource::blockEvent(int x, int y, int z, int p4, int p5)
    {
        ASSERT_MAIN_THREAD;

        BlockPos pos(x, y, z);
        BlockID  id = getBlockId(pos);

        if (id != 0)
            Block::mBlocks[id]->vFunc0x12C(*this, pos, p4, p5);

        fireBlockEvent(x, y, z, p4, p5);
    }

    // FUN_0x174124
    void BlockSource::blockEvent(const BlockPos &pos, int p2, int p3)
    {
        blockEvent(pos.x, pos.y, pos.z, p2, p3);
    }

    // FUN_0x176658
    void BlockSource::fireAreaChanged(const BlockPos &min, const BlockPos &max)
    {
        ASSERT_MAIN_THREAD;

        for (auto &listener : mListeners)
            listener->onAreaChanged(*this, min, max);
    }

    // FUN_0x178B70
    void BlockSource::fireBrightnessChanged(const BlockPos &pos)
    {
        ASSERT_MAIN_THREAD;

        for (auto &listener : mListeners)
            listener->onBrightnessChanged(*this, pos);
    }

    // FUN_0x174648
    BlockID BlockSource::getBlockId(const BlockPos &pos)
    {
        if (pos.y < 0 || pos.y >= mMaxHeight)
            return BlockID::AIR;

        LevelChunk *lc = getLevelChunk(ChunkPos(pos));
        return lc ? lc->getBlock(ChunkBlockPos(pos)) : BlockID::AIR;
    }

    // FUN_0x176778
    BlockData BlockSource::getBlockAndData(const BlockPos &pos)
    {
        if (pos.y < 0 || pos.y >= mMaxHeight)
            return BlockData();

        LevelChunk *lc = getLevelChunk(ChunkPos(pos));
        return lc ? lc->getBlockAndData(ChunkBlockPos(pos)) : BlockData();
    }

    // FUN_0x17AAD8
    Block &BlockSource::getBlock(const BlockPos &pos)
    {
        return *Block::mBlocks[getBlockId(pos)];
    }

    // FUN_0x17AB00
    Block &BlockSource::getBlock(int x, int y, int z)
    {
        return getBlock(BlockPos(x, y, z));
    }

    // FUN_0x1762A8
    BlockEntity *BlockSource::getBlockEntity(const BlockPos &pos)
    {
        LevelChunk *lc = getLevelChunk(ChunkPos(pos));
        return lc ? lc->getBlockEntity(ChunkBlockPos(pos)) : nullptr;
    }

    // FUN_0x1762F4
    BlockEntity *BlockSource::getBlockEntity(int x, int y, int z)
    {
        return getBlockEntity(BlockPos(x, y, z));
    }

    // FUN_0x176B88
    bool BlockSource::setBlockAndData(const BlockPos &pos, BlockData block, char updateFlags, Entity *placer, gstd::unique_ptr<BlockEntity> te)
    {
        ASSERT(block.data >= 0 && block.data <= 0xf, "Invalid data");

        if (pos.y < 0 || pos.y >= mMaxHeight)
            return false;

        LevelChunk *lc = getLevelChunk(ChunkPos(pos));

        if (!lc || lc->m0x28)
            return false;

        bool f = (!mAllowUnpopulatedChunks && lc->getState() == 6);

        ChunkBlockPos chunkBlockPos(pos);
        BlockData     prev = lc->setBlockAndData(chunkBlockPos, block, (f ? this : nullptr), std::move(te));
        block              = lc->getBlockAndData(chunkBlockPos);

        Block *pumpkin     = *reinterpret_cast<Block **>(0xA34884);
        Block *lit_pumpkin = *reinterpret_cast<Block **>(0xA34898);

        bool f2 = block.id == pumpkin->getId() || block.id == lit_pumpkin->getId() && block == BlockData(BlockID::AIR);

        if ((prev != block && f) || updateFlags & 16)
            blockChanged(pos, block, prev, updateFlags, placer);

        return prev != block || f2;
    }

    // FUN_0x176B24
    bool BlockSource::setBlockAndData(const BlockPos &pos, BlockData block, char updateFlags, Entity *placer)
    {
        return setBlockAndData(pos, block, updateFlags, placer, nullptr);
    }

    // FUN_0x176AC0
    bool BlockSource::setBlockAndData(const BlockPos &pos, BlockID id, DataID data, char updateFlags, Entity *placer)
    {
        return setBlockAndData(pos, BlockData(id, data), updateFlags, placer, nullptr);
    }

    // FUN_0x1753E8
    void BlockSource::removeBlock(const BlockPos &pos)
    {
        setBlockAndData(pos, BlockData(), (int)UpdateFlag::Default, nullptr);
    }

    // FUN_0x178910
    int BlockSource::getAllocatedHeight(const BlockPos &pos)
    {
        LevelChunk *lc = getLevelChunk(ChunkPos(pos));
        return lc ? lc->getSubChunks().size() << 4 : 0;
    }

    // FUN_0x175828
    bool BlockSource::isEmptyBlock(const BlockPos &pos)
    {
        return getBlockId(pos) == 0;
    }

    // FUN_0x175850
    bool BlockSource::isEmptyBlock(int x, int y, int z)
    {
        return isEmptyBlock(BlockPos(x, y, z));
    }

    // FUN_0x17947C
    bool BlockSource::isTransparent(const BlockPos &pos)
    {
        return getBlock(pos).isTransparent();
    }

    // FUN_0x175294
    bool BlockSource::hasChunkAt(const Bounds &bounds)
    {
        for (auto &pos : bounds)
        {
            if (!getLevelChunk(ChunkPos(pos)))
                return false;
        }

        return true;
    }

    // FUN_0x175360
    bool BlockSource::hasChunkAt(const BlockPos &pos, int r)
    {
        return hasChunkAt(Bounds(BlockPos(pos.x - r, pos.y, pos.z - r), BlockPos(pos.x + r, pos.y, pos.z + r), mChunkSource.getChunkSide(), false));
    }

    bool BlockSource::checkBlockDestroyPermissions(Player &player, const BlockPos &pos, const ItemInstance &item, bool generateParticle)
    {
        return reinterpret_cast<bool (*)(BlockSource *, Player &, const BlockPos &, const ItemInstance &, bool)>(0x179C9C)(this, player, pos, item, generateParticle);
    }

}    // namespace MC3DSPluginFramework