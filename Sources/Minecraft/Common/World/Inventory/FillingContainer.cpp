#include "FillingContainer.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x6E03EC
    int FillingContainer::getLinkedSlotsCount()
    {
        return mLinkedSlots.size();
    }

    LocalPlayer *FillingContainer::getLocalPlayer()
    {
        return mLocalPlayer;
    }

    gstd::vector<ItemInstance> &FillingContainer::getItems()
    {
        return mItems;
    }

    // FUN_0x3182DC
    void FillingContainer::_release(int slot)
    {
        ASSERT(slot >= getLinkedSlotsCount(), "Trying to release a linked slot");

        if (slot < getLinkedSlotsCount())
            slot = slot < 0 ? -1 : mLinkedSlots[slot];    // why -1?

        ItemInstance &itemInstance = mItems[slot];

        if (itemInstance.mUnk1 && itemInstance.mItem && !itemInstance.isNull())
            setItem(slot, ItemInstance::EMPTY_ITEM);
    }

    // FUN_0x6E0030
    int FillingContainer::getLinkedSlot(int slot)
    {
        return (slot < 0 || mLinkedSlots.size() <= slot) ? -1 : mLinkedSlots[slot];
    }

    // FUN_0x6E0634
    // +0x10
    ItemInstance &FillingContainer::getItem(int idx)
    {
        if (idx <= -1 || idx > mItems.size())
            return ItemInstance::EMPTY_ITEM;

        if (idx >= mLinkedSlots.size())
            return mItems[idx];

        int i = mLinkedSlots[idx];

        if (i >= mLinkedSlots.size() && i < getContainerSize())
            return getItem(i);

        return ItemInstance::EMPTY_ITEM;
    }

    // FUN_0x318224
    // +0x1C
    void FillingContainer::setItem(int slot, const ItemInstance &set)
    {
        if (slot >= 0 && slot < mItems.size())
        {
            mItems[slot] = set;
            vFunc0x50(slot);
        }
    }

    // FUN_0x6E023C
    // +0x28
    size_t FillingContainer::getContainerSize()
    {
        return mItems.size();
    }

    // FUN_0x6E0060
    int FillingContainer::vFunc0x2C()
    {
        return 0xFE;
    }

    // FUN_0x318714
    void FillingContainer::vFunc0x34()
    {
        return;
    }

    // FUN_0x317554
    // +0x70
    int FillingContainer::getNextEmptySlot()
    {
        for (int i = getLinkedSlotsCount(); i < getContainerSize(); ++i)
            if (getItem(i).isNull())
                return i;

        return -1;
    }

    // FUN_0x318134
    void FillingContainer::vFunc0x80(ItemInstance &, int)
    {
        return;
    }
}    // namespace MC3DSPluginFramework