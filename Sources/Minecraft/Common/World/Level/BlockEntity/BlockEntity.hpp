#pragma once

#include "Minecraft/Common/World/Item/ItemInstance.hpp"
#include "Minecraft/Common/World/Phys/AABB.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/gstd/gstd_multimap.hpp"

namespace MC3DSPluginFramework
{
    class Block;
    class BlockSource;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\block\\entity\\BlockEntity.cpp"
    class BlockEntity
    {
        USE_GAME_ALLOCATOR
    public:
        // createBlockEntity 0x38AC4C

        BlockEntity(BlockEntityType type, const BlockPos &pos);
        virtual ~BlockEntity();

        virtual void load(const CompoundTag &tag);
        virtual bool save(CompoundTag &tag);
        virtual bool saveWithoutPos(CompoundTag &tag);
        virtual void vFunc0x14();
        virtual void vFunc0x18();

        // FUN_0x173734
        // +0x1C
        virtual void tick(BlockSource &region);

        virtual void vFunc0x20() = delete;

        virtual void vFunc0x24();
        virtual bool isMovable() const;
        virtual char vFunc0x2C();

        // FUN_0x173038
        // +0x30
        virtual void vFunc0x30();

        virtual void          onPlace(BlockSource &region);
        virtual void          vFunc0x38();
        virtual void          vFunc0x3C();
        virtual void          vFunc0x40();
        virtual void          triggerEvent(int b0, int b1);
        virtual void          clearCache();
        virtual void          vFunc0x4C();
        virtual float         vFunc0x50();
        virtual int           vFunc0x54();
        virtual BlockEntity  *getCrackEntity(BlockSource &region, const BlockPos &pos);
        virtual void          vFunc0x5C() = delete;
        virtual gstd::string &getCustomName();
        virtual gstd::string  getName();

    public:
        BlockEntityType getType() const
        {
            return mType;
        }

        // FUN_0x173EF0
        void setPos(const BlockPos &pos)
        {
            mPos = pos;
        }

        // FUN_0x173EC8
        bool isType(BlockEntityType type) const
        {
            return mType == type;
        }

    private:
        // 0x9999FC

        int             mTickCount;    // +0x4
        Block          *mBlock;    // +0x8
        float           m0xC;
        float           m0x10;
        float           m0x14;
        float           m0x18;
        float           m0x1C;
        BlockPos        mPos;    // +0x20
        AABB            mAABB;    // +0x2C
        int             mData;    // +0x48
        BlockEntityType mType;    // +0x4C
        int             mRunningId;    // +0x50
        u8              m0x54;
        u8              mMovable;
        u8              m0x56;
        u8              m0x57;
        gstd::string    mCustomName;    // +0x58
        bool            mNamed;    // +0x5C
        bool            mChanged;    // +0x5D
    };
}    // namespace MC3DSPluginFramework