#include "Minecraft/Common/World/Entity/Entity.hpp"
#include "../Level/BlockSource.hpp"
#include "../Level/Level.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x5F741C
    // FUN_0x724F54
    Level &Entity::getLevel()
    {
        ASSERT(mLevel, "Entity was not placed in a level");
        return *mLevel;
    }

    BlockSource &Entity::getRegion()
    {
        return *mRegion;
    }

    // 多分参照返し
    Dimension &Entity::getDimension()
    {
        ASSERT(mRegion, "This entity doesn't have a region right now");
        return mRegion->getDimension();
    }

    Vec3<float> Entity::getAttachPos(int p1)
    {
        return reinterpret_cast<Vec3<float> (*)(Entity *, int)>(0x723714)(this, p1);
    }

    // FUN_0x5E9584
    void Entity::setUniqueID(UniqueID ID)
    {
        ASSERT(ID, "Invalid ID");
        ASSERT(!mUniqueID, "This entity already has a unique ID you villain");
        mUniqueID = ID;
    }

    bool Entity::hasCategory(EntityCategory category)
    {
        return reinterpret_cast<bool (*)(Entity *, EntityCategory)>(0x723678)(this, category);
    }

    // FUN_0x723CAC
    bool Entity::getSharedFlag(SynchedEntityData::EntitySharedFlag flag)
    {
        return mSynchedEntityData.getFlag<s64>(0, (int)flag);
    }

    // FUN_0x725588
    bool Entity::isRemoved() const
    {
        return mRemoved;
    }

    // FUN_0x71439C
    bool Entity::isGliding()
    {
        return getSharedFlag(SynchedEntityData::EntitySharedFlag::Gliding);
    }

    // FUN_0x7252CC
    bool Entity::isGlobal() const
    {
        return mGlobal;
    }

    // FUN_0x724EA4
    bool Entity::hasType(int type) const
    {
        return getEntityTypeId() == type;
    }

    // FUN_0x723618
    UniqueID &Entity::getUniqueID()
    {
        return reinterpret_cast<UniqueID &(*)(Entity *)>(0x723618)(this);
    }

    // FUN_0x723990
    RuntimeID Entity::getRuntimeID()
    {
        ASSERT(mRuntimeID, "Runtime ID has not been set!");
        return mRuntimeID;
    }

    // FUN_0x5F63FC
    // +0x28
    void Entity::vFunc0x28()
    {
        m0xD49 = false;

        if (!getLevel().isClientSide())
        {
            initializeComponents(m0x4);
        }

        m0xD49 = true;
    }

    // FUN_0x5EE7B4
    // +0x2C
    int Entity::getOwnerEntityType()
    {
        Entity *e = getLevel().fetchEntity(getOwnerId().raw, false);

        if (e)
            return e->getEntityTypeId();

        return 1;
    }

    // FUN_0x5F20CC
    // +0x218
    void Entity::playSynchronizedSound(char type, const Vec3<float> &pos, int data, bool isGlobal)
    {
        if (isSilent())
            return;

        bool isBaby = getSharedFlag(SynchedEntityData::EntitySharedFlag::Baby);
        getLevel().broadcastSoundEvent(getRegion(), type, pos, data, getEntityTypeId(), isBaby, isGlobal);
    }
}    // namespace MC3DSPluginFramework