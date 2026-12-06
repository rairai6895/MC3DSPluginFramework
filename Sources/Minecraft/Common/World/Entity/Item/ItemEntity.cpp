#include "ItemEntity.hpp"
#include "../../Level/Level.hpp"
#include "../Player/Player.hpp"
#include "Minecraft/Common/World/Item/Item.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x155890
    // +0x4
    void ItemEntity::vFunc0x4()
    {
        if (!m0xD49)
        {
            _validateItem();
            vFunc0x290(0.25f, 0.25f);
        }
    }

    // FUN_0x1554E4
    // +0x100
    void ItemEntity::playerTouch(Player *player)
    {
        if (getLevel().isClientSide())
            return;

        if (mDummyThrowTime || mThrowTime || !player->isAlive())
            return;

        if (player->getSupplies().add(mItemInstance))
            remove();
    }

    // FUN_0x6959DC
    // +0x120
    int ItemEntity::vFunc0x120()
    {
        return 1;
    }

    // FUN_0x6959EC
    // +0x180
    bool ItemEntity::isInvulnerableTo(const DamageSource &source)
    {
        if ((source.getCause() == DamageSource::Cause::BlockExplosion) || (source.getCause() == DamageSource::Cause::EntityExplosion))
        {
            Item *item = mItemInstance.mItem;
            if (item && item->mExplodable)
                return Entity::isInvulnerableTo(source);
        }

        return true;
    }

    // FUN_0x6959E4
    // +0x1D4
    int ItemEntity::getEntityTypeId() const
    {
        return 0x40;
    }

    // FUN_0x695A44
    // +0x1E0
    UniqueID ItemEntity::getOwnerId()
    {
        return UniqueID(mSynchedEntityData.getInt64(5));
    }

    // FUN_0x695A64
    // +0x1E8
    AABB ItemEntity::vFunc0x1E8()
    {
        return m0x288;
    }

    // FUN_0x695A74
    // +0x240
    bool ItemEntity::vFunc0x240()
    {
        return !mRemoved;
    }

    // FUN_0x155DDC
    // +0x29C
    bool ItemEntity::hurt(const DamageSource &source, int damage)
    {
        markHurt();
        mHealth -= damage;

        if (mHealth < 1)
            remove();

        return false;
    }

    // FUN_0x155B90
    // +0x2A8
    void ItemEntity::readAdditionalSaveData(CompoundTag *tag)
    {
        mHealth                    = tag->getShort("Health") & 0xFF;
        mAge                       = tag->getShort("Age");
        const CompoundTag *itemTag = tag->getCompound("Item");

        if (!itemTag)
        {
            ASSERT(itemTag, "Item is corrupted!");
        }
        else
        {
            mItemInstance.load(*itemTag);
        }

        s64 ownerId = tag->getInt64("OwnerID");
        mSynchedEntityData.set(5, ownerId);
        _validateItem();
    }

    // FUN_0x155A68
    // +0x2AC
    void ItemEntity::addAdditionalSaveData(CompoundTag *tag)
    {
        tag->putShort("Health", mHealth);
        tag->putShort("Age", mAge);
        tag->putCompound("Item", mItemInstance.toNbt());
        tag->putInt64("OwnerID", mSynchedEntityData.getInt64(5));
    }

    void ItemEntity::_validateItem()
    {
        reinterpret_cast<void (*)(ItemEntity *)>(0x155684)(this);
    }
}    // namespace MC3DSPluginFramework