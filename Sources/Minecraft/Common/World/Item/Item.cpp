#include "Item.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x578FC8
    // +0x8
    void Item::setIcon() {}

    // FUN_0x578FAC
    // +0xC
    void Item::Unknown2() {}

    // FUN_0x56E320
    // +0x10
    void Item::setMaxStackSize(u8 set)
    {
        mMaxStackSize = set;
    }

    // FUN_0x560B74
    // +0x14
    void Item::setMotion(u16 set)
    {
        mMotionId = set;
    }

    // FUN_0x56E314
    // +0x20
    void Item::setHandEquipped()
    {
        m0x21 = true;
    }

    // FUN_0x578EE8
    // +0x2C
    void Item::setRequiresWorldBuilder(u8 set)
    {
        mRequiresWorldBuilder = set;
    }

    // FUN_0x56C348
    // +0x30
    void Item::setExplodable(u8 set)
    {
        mExplodable = set;
    }

    // FUN_0x560B6C
    // +0x34
    void Item::setIsGlint(bool set)
    {
        mGlint = set;
    }

    // FUN_0x56E448
    // +0x38
    void Item::setShouldDespawn(u8 set)
    {
        m0x29 = set;
    }

    // FUN_0x71B478
    // +0x3C
    int Item::getBlockShape()
    {
        return -1;
    }

    // FUN_0x71B700
    // +0x44
    bool Item::canDestroySpecial(const Block &block)
    {
        return false;
    }

    // FUN_0x71B850
    // +0x48
    int Item::getLevelDataForAuxValue()
    {
        return 0;
    }

    // FUN_0x71B68C
    // +0x4C
    u8 Item::isStackedByData()
    {
        return m0x22;
    }

    // FUN_0x71B134
    // +0x50
    u16 Item::getMaxDamage() const
    {
        return mMaxDamage;
    }

    // FUN_0x71B5D8
    // +0x54
    int Item::getAttackDamage()
    {
        return 0;
    }

    // FUN_0x71B5D0
    // +0x58
    bool Item::isHandEquipped()
    {
        return m0x21;
    }

    // FUN_0x71C0C4
    // +0x5C
    bool Item::isArmor()
    {
        return false;
    }

    // FUN_0x71C0CC
    // +0x64
    bool Item::hasGlint(const ItemInstance &itemInstance) const
    {
        return itemInstance.isEnchanted() || mGlint;
    }

    // FUN_0x71B128
    // +0x68
    int Item::isThrowable()
    {
        return 0;
    }

    // FUN_0x71B7FC
    // +0x6C
    bool Item::canDestroyInCreative() const
    {
        return true;
    }

    // FUN_0x71B48C
    // +0x70
    bool Item::isDestructive() const
    {
        return false;
    }

    // FUN_0x71B6F0
    // +0x74
    int Item::isLiquidClipItem()
    {
        return 0;
    }

    // FUN_0x71B6F8
    // +0x78
    int Item::requiresInteract()
    {
        return 0;
    }

    // FUN_0x71B784
    // +0x80
    int Item::isValidRepairItem()
    {
        return 0;
    }

    // FUN_0x71B58C
    // +0x84
    u16 Item::getEnchantSlot() const
    {
        bool isBook = ((mItemId == getInstance(ItemId::book)->mItemId) || (mItemId == getInstance(ItemId::enchanted_book)->mItemId));
        return isBook ? 32767 : 0;
    }

    // FUN_0x71B610
    // +0x88
    bool Item::getEnchantValue() const
    {
        return mItemId == getInstance(ItemId::book)->mItemId;
    }

    // FUN_0x71C114
    // +0x8C
    int Item::isComplex()
    {
        return 0;
    }

    // FUN_0x71B694
    // +0x98
    int Item::uniqueAuxValues()
    {
        return 0;
    }

    // FUN_0x71C0F4
    // +0x9C
    Color Item::getColor(const ItemInstance &itemInstance)
    {
        return Color::WHITE;
    }

    // FUN_0x71B120
    // +0xA0
    int Item::isTintable()
    {
        return 0;
    }

    //  FUN_0x71C0EC
    // +0xA8
    int Item::dispense()
    {
        return 0;
    }

    // FUN_0x71B604
    // +0xB4
    float Item::getDestroySpeed()
    {
        return 1;
    }

    // FUN_0x71B480
    // +0xBC
    int Item::interactEnemy(Entity *, Entity *)
    {
        return 0;
    }

    // FUN_0x71C11C
    // +0xC0
    bool Item::mineBlock(ItemInstance &itemInstance, BlockID id, int x, int y, int z, Entity *e)
    {
        Block *block = Block::mBlocks[id];

        if (block && block->vFunc0x54())
        {
            itemInstance.hurtAndBreak(2, e);
        }

        return true;
    }

    // FUN_0x71B798
    // +0xC4
    gstd::string Item::buildDescriptionName()
    {
        return I18n::get(getDescriptionId() + ".name");
    }

    // FUN_0x71B684
    // +0xD4
    u8 Item::getMaxStackSize(const ItemInstance &itemInstance) const
    {
        return mMaxStackSize;
    }

    // FUN_0x71B488
    // +0xD8
    void Item::vFunc0xD8(ItemInstance &instance, Level *level, LocalPlayer *player, int p3, int p4)
    {
        return;
    }

    // FUN_0x71B130
    // +0xDC
    void Item::vFunc0xDC()
    {
        return;
    }

    // FUN_0x71B5E8
    // +0xE0
    int Item::getCooldownType()
    {
        return -1;
    }

    // FUN_0x71B5E0
    // +0xE4
    int Item::getCooldownTime()
    {
        return 0;
    }

    // FUN_0x71B804
    // +0xEC
    int Item::getAnimationFrameFor(Player *)
    {
        return 0;
    }

    // FUN_0x71B118
    // +0xF0
    bool Item::isBlock()
    {
        return false;
    }

    // FUN_0x71B5C8
    // +0xF8
    int Item::vFunc0xF8()
    {
        return 0;
    }

    // FUN_0x71B494
    // +0xFC
    bool Item::vFunc0xFC()
    {
        return m0x1C;
    }

    // FUN_0x71B78C
    // +0x104
    bool Item::calculatePlacement(const ItemInstance &, Entity *, const BlockFace &, const BlockPos &)
    {
        return false;
    }

}    // namespace MC3DSPluginFramework