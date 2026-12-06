#include "BlockEntity.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x173F50
    BlockEntity::BlockEntity(BlockEntityType type, const BlockPos &pos) :
        mTickCount(0),
        mBlock(nullptr),
        m0xC(0),
        m0x10(0),
        m0x14(0),
        m0x18(0),
        m0x1C(0),
        mPos(pos),
        mAABB((Vec3<float>(pos) + *(Vec3<float> *)0xB17278), Vec3<float>(pos)),
        mData(0),
        mType(type),
        mRunningId(++(*(int *)0xA34CE0)),
        m0x54(0),
        mMovable(1),
        m0x56(0),
        m0x57(0),
        mNamed(0),
        mChanged(true)
    {
        Vec3<float> min(mPos);
        mAABB.set(min, min + *(Vec3<float> *)0xB17278);
    }

    // FUN_0x173640
    // +0x8
    void BlockEntity::load(const CompoundTag &tag)
    {
        if (tag.contains("isMovable"))
            mMovable = tag.getBool("isMovable");

        if (tag.contains("CustomName"))
            mCustomName = tag.getString("CustomName");
    }

    // FUN_0x69DBAC
    // +0xC
    bool BlockEntity::save(CompoundTag &tag)
    {
        auto &classIdMap = *(gstd::multimap<BlockEntityType, gstd::string> *)0xB11264;
        auto  it         = classIdMap.find(mType);
        if (it == classIdMap.end())
        {
            LOG_V(0x40000000, LogLevel::Error, "TileEntityType %d is missing a mapping! This is a bug!\n", mType);
            return false;
        }

        tag.putString("id", it->second);
        tag.putInt("x", mPos.x);
        tag.putInt("y", mPos.y);
        tag.putInt("z", mPos.z);
        tag.putByte("isMovable", mMovable);

        if (!mCustomName.empty())
            tag.putString("CustomName", mCustomName);

        return true;
    }

    // FUN_0x17359C
    // +0x10
    bool BlockEntity::saveWithoutPos(CompoundTag &tag)
    {
        bool result = save(tag);
        tag.remove("x");
        tag.remove("y");
        tag.remove("z");
        return result;
    }

    // FUN_0x69DB9C
    // +0x14
    void BlockEntity::vFunc0x14()
    {
        return;
    }

    // FUN_0x17301C
    // +0x18
    void BlockEntity::vFunc0x18()
    {
        return;
    }

    // FUN_0x173F1C
    // +0x24
    void BlockEntity::vFunc0x24()
    {
        return;
    }

    // FUN_0x173F14
    // +0x28
    bool BlockEntity::isMovable() const
    {
        return mMovable;
    }

    // FUN_0x173590
    // +0x2C
    char BlockEntity::vFunc0x2C()
    {
        return m0x56;
    }

    // FUN_0x173F10
    // +0x34
    void BlockEntity::onPlace(BlockSource &region)
    {
        return;
    }

    // FUN_0x173034
    // +0x38
    void BlockEntity::vFunc0x38()
    {
        return;
    }

    // FUN_0x173F0C
    // +0x3C
    void BlockEntity::vFunc0x3C()
    {
        return;
    }

    // FUN_0x173F4C
    // +0x40
    void BlockEntity::vFunc0x40()
    {
        return;
    }

    // FUN_0x172FBC
    // +0x44
    void BlockEntity::triggerEvent(int b0, int b1)
    {
        return;
    }

    // FUN_0x172A6C
    // +0x48
    void BlockEntity::clearCache()
    {
        mBlock = nullptr;
        mData  = -1;
    }

    // FUN_0x173598
    // +0x4C
    void BlockEntity::vFunc0x4C()
    {
        return;
    }

    // FUN_0x69DBA0
    // +0x50
    float BlockEntity::vFunc0x50()
    {
        return 0.f;
    }

    // FUN_0x69DB94
    // +0x54
    int BlockEntity::vFunc0x54()
    {
        return 0;
    }

    // FUN_0x173030
    // +0x58
    BlockEntity *BlockEntity::getCrackEntity(BlockSource &region, const BlockPos &pos)
    {
        return this;
    }

    // FUN_0x69DB8C
    // +0x60
    gstd::string &BlockEntity::getCustomName()
    {
        return mCustomName;
    }

    // FUN_0x69DDD4
    // +0x64
    gstd::string BlockEntity::getName()
    {
        return *(gstd::string *)0xA332D8;
    }
}    // namespace MC3DSPluginFramework