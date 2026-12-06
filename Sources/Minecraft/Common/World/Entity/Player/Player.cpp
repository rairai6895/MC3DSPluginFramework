#include "Player.hpp"
#include "Minecraft/Common/Client/Game/ClientInstance.hpp"
#include "Minecraft/Common/Client/Input/ClientInputHandler.hpp"
#include "Minecraft/Common/World/Level/Material/Material.hpp"

namespace MC3DSPluginFramework
{

    // FUN_0x725F94
    int Player::findMapSlotByUuid(s64 uuid)
    {
        gstd::string target = gstd::to_string(uuid);

        for (int i = 0; i < 32; ++i)
        {
            ItemInstance &item = mMaps[i];

            if (!item.hasNbt())
                continue;

            gstd::string &mapUuid = item.mNbt->getString("map_uuid");
            if (mapUuid == target)
                return i;
        }

        return -1;
    }

    // FUN_0x725F7C
    NetworkIdentifier Player::getClientId()
    {
        return mClientId;
    }

    // FUN_0x600D6C
    void Player::setSelectedItem(const ItemInstance &item)
    {
        mPlayerInventoryProxy->setSelectedItem(item);
    }

    // FUN_0x726BA0
    float Player::getDestroySpeed(const Block &block)
    {
        return reinterpret_cast<float (*)(Player *, const Block &)>(0x726BA0)(this, block);
    }

    // FUN_0x727510
    float Player::getDestroyProgress(const Block &block)
    {
        if (block.mDestroySpeed < 0.0f)
            return 0.0f;

        if (!block.mMaterial->mAlwaysDestroyable && !getSupplies().getSelectedItem().canDestroySpecial(block))
            return getDestroySpeed(block) / block.mDestroySpeed * 0.01f;

        return getDestroySpeed(block) / block.mDestroySpeed * (1.0f / 30.0f);
    }

    // FUN_0x727604
    bool Player::canInstantBuild()
    {
        return (mAbilities.getBool(Abilities::INSTABUILD) && (mAbilities.getPermissionsLevel() != 0));
    }

    // FUN_0x725D24
    bool Player::canDestroy(const Block &block)
    {
        return (block.mMaterial->mAlwaysDestroyable) ? true : mPlayerInventoryProxy->getSelectedItem().canDestroySpecial(block);
    }

    // FUN_0x726D50
    ItemInstance &Player::getSelectedItem()
    {
        return mPlayerInventoryProxy->getSelectedItem();
    }

    // FUN_0x604134
    // +0x510
    bool Player::canOpenContainer()
    {
        return (bool)mContainerManager;
    }

    // FUN_0x6002DC
    // +0x594
    void Player::startCooldown(Item *item)
    {
        int type = item->getCooldownType();

        if (type != -1)
            mCooldowns[type] = item->getCooldownTime();
    }

    // FUN_0x727698
    // +0x598
    int Player::getItemCooldownLeft(int type)
    {
        return (type != -1) ? mCooldowns[type] : 0;
    }

    // FUN_0x7273FC
    // +0x59C
    bool Player::isItemInCooldown(int type)
    {
        return getItemCooldownLeft(type) > 0;
    }
}    // namespace MC3DSPluginFramework