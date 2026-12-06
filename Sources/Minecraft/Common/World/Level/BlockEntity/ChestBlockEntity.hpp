#pragma once

#include "Minecraft/Common/World/Inventory/FillingContainer.hpp"
#include "Minecraft/Common/World/Level/BlockEntity/BlockEntity.hpp"

namespace MC3DSPluginFramework
{
    class BlockSource;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\block\\entity\\ChestBlockEntity.cpp"
    class ChestBlockEntity : public BlockEntity, public FillingContainer
    {
        USE_GAME_ALLOCATOR
    public:
        // FUN_0x30D9B8
        // +0x0
        ~ChestBlockEntity() override;

        bool canPairWith(const ChestBlockEntity *other, const BlockPos &pos)
        {
            return reinterpret_cast<bool (*)(const ChestBlockEntity *, const ChestBlockEntity *, const BlockPos &)>(0x30BC40)(this, other, pos);
        }

        void triggerEvent(bool unknown, int b1)
        {
            reinterpret_cast<void (*)(ChestBlockEntity *, bool, int)>(0x30BE94)(this, unknown, b1);
        }

        void _validatePairedChest(BlockSource *blocksource)
        {
            reinterpret_cast<void (*)(ChestBlockEntity *, BlockSource *)>(0x30C3DC)(this, blocksource);
        }

        void onPlace(BlockSource *blocksource)
        {
            reinterpret_cast<void (*)(ChestBlockEntity *, BlockSource *)>(0x30CE70)(this, blocksource);
        }

        void pairWith(ChestBlockEntity *other, u32 unknown)
        {
            reinterpret_cast<void (*)(ChestBlockEntity *, ChestBlockEntity *, u32)>(0x30D1F4)(this, other, unknown);
        }

        // FUN_0x6DC544
        ItemInstance &getItem(int index)
        {
            ChestBlockEntity *low = this;
            ChestBlockEntity *high;
            if ((mPairLead & 1) == 0)
            {
                high = this;
                low  = mLargeChestPaired;
            }
            else
            {
                high = mLargeChestPaired;
            }

            if (26 < index)
                return high->mItems[index - 27];

            ASSERT(low, "You should access a valid chest");
            return low->mItems[index];
        }

    private:
        // 0x9B25A4
        // 0x9B2658

        float               mAnimSpeed;    // +0xC4 1
        bool                mIsEnderChest;    // +0xC8 テクスチャ
        char                m0xC9;    // +0xC9
        float               m0xCC;    // 0.5
        float               mAnimFrame1;    // +0xD0
        float               mAnimFrame2;    // +0xD4
        bool                mOpened;    // +0xD8
        int                 m0xDC;    // +0xDC 開いてる時間
        u8                  mPairLead;    // +0xE0 bit
        int                 m0xE4;    // +0xE4
        int                 m0xE8;    // +0xE8
        ChestBlockEntity   *mLargeChestPaired;    // +0xEC
        BlockPos            mPairPos;    // +0xF0
        char                m0xFC;    // +0xFC
        gstd::map<u32, u32> m0x100;    // +0x100
    };
}    // namespace MC3DSPluginFramework