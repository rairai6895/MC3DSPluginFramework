#include "PlayerInventoryProxy.hpp"
#include "Minecraft/Common/Client/Gui/GuiData.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"

namespace MC3DSPluginFramework
{
    void PlayerInventoryProxy::FUN_00317198(int slot, const ItemInstance &p2)
    {
        if (p2.isNull())
        {
            mInventory->_release(slot);
            return;
        }

        mInventory->getItems()[slot] = p2;
    }

    // FUN_0x3F9250
    // +0x0
    void PlayerInventoryProxy::containerSizeChanged(int p1)
    {
        if (p1 != 0)
            return;

        if (mSelectedContainerId != 0x7B)
            return;

        mSelectedInventorySlot = 0;
        mSelectedContainerId   = 0;

        LocalPlayer *p = mInventory->getLocalPlayer();

        if (p && p->isLocalPlayer())
            p->getClient().getGuiData().setSelectedInventorySlot(mSelectedInventorySlot);
    }

    // FUN_0x703950
    int PlayerInventoryProxy::getFixedInventorySize()
    {
        return reinterpret_cast<int (*)()>(0x703950)();
    }

    // FUN_0x3F8EE4
    void PlayerInventoryProxy::selectSlot(int slot, int containerId)
    {
        int maxSlot = containerId == 0x7B ? getFixedInventorySize() : 9;

        if (slot >= 0 && slot < maxSlot)
        {
            mSelectedInventorySlot = slot;
            mSelectedContainerId   = containerId;

            LocalPlayer *p = mInventory->getLocalPlayer();

            if (p && p->isLocalPlayer())
            {
                p->getClient().getGuiData().setSelectedInventorySlot(mSelectedInventorySlot);
            }
        }
    }

    // FUN_0x703988
    bool PlayerInventoryProxy::add(const ItemInstance &item)
    {
        return mInventory->vFunc0x6C(item);
    }

    // FUN_0x3F90DC
    void PlayerInventoryProxy::setSelectedItem(const ItemInstance &item)
    {
        if (mSelectedContainerId == 0x7B)
            return;

        int    linkedSlot  = mInventory->getLinkedSlot(mSelectedInventorySlot);
        size_t linkedCount = mInventory->getLinkedSlotsCount();

        if (linkedCount <= linkedSlot && linkedSlot < mInventory->getContainerSize())
        {
            mInventory->setItem(linkedSlot, item);
        }
    }

    // FUN_0x3F9054
    ItemInstance &PlayerInventoryProxy::getSelectedItem()
    {
        return reinterpret_cast<ItemInstance &(*)(PlayerInventoryProxy *)>(0x3F9054)(this);
    }

    // FUN_0x3F96E8
    void PlayerInventoryProxy::removeItem(int slot, int containerId)
    {
        if (containerId == 0)
            mInventory->vFunc0x78(slot);
    }

    // FUN_0x703998
    ItemInstance &PlayerInventoryProxy::getItem(int idx, int selectedContainerId)
    {
        return selectedContainerId != 0x7B ? mInventory->getItem(idx) : ItemInstance::EMPTY_ITEM;
    }

    // FUN_0x3170DC
    Inventory *PlayerInventoryProxy::getInventory() const
    {
        return mInventory.get();
    }

    // FUN_0x7039BC
    gstd::vector<ItemInstance *> PlayerInventoryProxy::getSlots() const
    {
        return mInventory->getSlots();
    }

    // FUN_0x6E03E4
    int PlayerInventoryProxy::getHotbarSize() const
    {
        return mInventory->getLinkedSlotsCount();
    }

    // FUN_0x703790
    SelectedSlot PlayerInventoryProxy::getSelectedSlot() const
    {
        return SelectedSlot(mSelectedContainerId, mSelectedInventorySlot);
    }

}    // namespace MC3DSPluginFramework