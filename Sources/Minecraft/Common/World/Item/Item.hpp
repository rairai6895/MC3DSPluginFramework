#pragma once

#include "ItemInstance.hpp"
#include "Minecraft/Common/Client/Locale/Language.hpp"
#include "Minecraft/Common/World/Level/Block/BlockData.hpp"
#include "Minecraft/Common/World/Level/BlockPos.hpp"
#include "Minecraft/Common/World/Phys/HitResult.hpp"
#include "Minecraft/Helper/GameEnums.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/src-deps/Core/Math/Color.hpp"

namespace MC3DSPluginFramework
{
    class Entity;
    class ItemInstance;

    class Item
    {
        USE_GAME_ALLOCATOR
    public:
        static constexpr size_t MAX_ITEMS = 0x200;
        static inline Item    **mItems    = (Item **)0xB0CEF0;
        // 0xA33F44 ブロックを除いたアイテム一覧？

        static void registerItem()
        {
            reinterpret_cast<void (*)()>(0x560FF0)();
        }

        static Item *getInstance(ItemId id)
        {
            return mItems[(u16)id];
        }

        bool isType(const Item *type) const
        {
            return this == type;
        }

        u16 getItemId()
        {
            return mItemId;
        }

        int getMaxDuration()
        {
            return mMaxDuration;
        }

        void *getFood()
        {
            return mFood;
        }

        gstd::string &getDescriptionId()
        {
            return mDescriptionId;
        }

    public:
        virtual ~Item();

        virtual void setIcon();
        virtual void Unknown2();
        virtual void setMaxStackSize(u8 set);
        virtual void setMotion(u16 set);
        virtual void setStackedByData() = delete;    // +0x18
        virtual void setMaxDamage()     = delete;    // +0x1C
        virtual void setHandEquipped();
        virtual void setUseAnimation()   = delete;    // +0x24
        virtual void setMaxUseDuration() = delete;    // +0x28
        virtual void setRequiresWorldBuilder(u8 set);
        virtual void setExplodable(u8 set);
        virtual void setIsGlint(bool set);
        virtual void setShouldDespawn(u8 set);
        virtual int  getBlockShape();
        virtual void canBeDepleted() = delete;    // +0x40
        virtual bool canDestroySpecial(const Block &block);
        virtual int  getLevelDataForAuxValue();
        virtual u8   isStackedByData();
        virtual u16  getMaxDamage() const;
        virtual int  getAttackDamage();
        virtual bool isHandEquipped();
        virtual bool isArmor();
        virtual void isDye() = delete;    // +0x60
        virtual bool hasGlint(const ItemInstance &itemInstance) const;
        virtual int  isThrowable();
        virtual bool canDestroyInCreative() const;
        virtual bool isDestructive() const;
        virtual int  isLiquidClipItem();
        virtual int  requiresInteract();
        virtual void appendFormattedHovertext() = delete;    // +0x7C
        virtual int  isValidRepairItem();
        virtual u16  getEnchantSlot() const;
        virtual bool getEnchantValue() const;
        virtual int  isComplex();
        virtual void isValidAuxValue() = delete;    // +0x90

        // FUN_0x71B5F0
        // +0x94
        virtual int getDamageChance(int);    // 耐久値バー系？

        virtual int   uniqueAuxValues();
        virtual Color getColor(const ItemInstance &itemInstance);
        virtual int   isTintable();

        // FUN_0x71BCCC
        // +0xA4
        virtual ItemInstance &use(const ItemInstance &itemInstance, Entity *e);

        virtual int dispense();

        // +0xAC
        virtual void useTimeDepleted(ItemInstance &, u32, u32);

        // +0xB0
        virtual void releaseUsing(ItemInstance &itemInstance, Entity *user, int durationLeft);

        virtual float getDestroySpeed();

        // FUN_0x71C104
        // +0xB8
        // hurtEnemy
        virtual void onCritical(ItemInstance &, int unused, Entity *);    // 耐久値を2減らす

        virtual int  interactEnemy(Entity *, Entity *);
        virtual bool mineBlock(ItemInstance &itemInstance, BlockID id, int x, int y, int z, Entity *e);

        virtual gstd::string buildDescriptionName();

        // FUN_0x71B858
        // +0xC8
        virtual gstd::string buildEffectDescriptionName(const ItemInstance &);    // 0x9D2C9C

        // FUN_0x71B13C
        // +0xCC
        virtual void vFunc0xCC(u32, u32);

        // FUN_0x71B49C
        // +0xD0
        virtual void vFunc0xD0(u32, u32);

        // +0xD4
        virtual u8   getMaxStackSize(const ItemInstance &itemInstance) const;
        virtual void vFunc0xD8(ItemInstance &instance, Level *level, LocalPlayer *player, int p3, int p4);
        virtual void vFunc0xDC();
        virtual int  getCooldownType();
        virtual int  getCooldownTime();

        // +0xE8
        virtual gstd::string vFunc0xE8(Entity *);

        // +0xEC
        virtual int getAnimationFrameFor(Player *);

        // +0xF0
        virtual bool isBlock();

        // FUN_0x71BFF8
        // +0xF4
        virtual void *getIcon(float animFrame, int p2) const;

        virtual int vFunc0xF8();

        virtual bool vFunc0xFC();

        // FUN_0x71B80C
        // +0x100
        virtual bool vFunc0x100(Entity *e, ItemInstance &itemInstance, const BlockFace &face, const BlockPos &pos);

        // +0x104
        virtual bool calculatePlacement(const ItemInstance &, Entity *, const BlockFace &face, const BlockPos &);

        // FUN_0x71BEF8
        // +0x108
        virtual bool placeBlock(ItemInstance &, Entity *, const BlockPos &);

        virtual void vFunc0x10C() = delete;    // +0x10C

        u8           mMaxStackSize;    // +0x4
        gstd::string mAtlasName;    // +0x8
        int          m0xC;    // +0xC
        u8           mIsAnimated;    // +0x10
        u16          mItemId;    // +0x12
        gstd::string mDescriptionId;    // +0x14
        gstd::string m0x18;    // +0x18
        u8           m0x1C;    // +0x1C
        u16          mMaxDamage;    // +0x1E
        bool         mGlint;    // +0x20
        bool         m0x21;    // +0x21
        bool         m0x22;    // +0x22
        bool         mRequiresWorldBuilder;    // +0x23
        int          mMaxDuration;    // +0x24
        u8           mExplodable;    // +0x28
        u8           m0x29;    // +0x29
        u8           m0x2A;    // +0x2A
        u8           m0x2B;    // +0x2B
        u8           mBlockId;    // +0x2C
        u16          mMotionId;    // +0x2E
        int          m0x30;    // +0x30
        int          m0x34;    // +0x34
        int          mIconTexture;    // +0x38
        int          m0x3C;    // +0x3C
        int          m0x40;    // +0x40
        int          m0x44;    // +0x44
        int          m0x48;    // +0x48
        int          m0x4C;    // +0x4C
        int          m0x50;    // +0x50
        int          m0x54;    // +0x54
        int          m0x58;    // +0x58
        int          m0x5C;    // +0x5C
        int          m0x60;    // +0x60
        int          m0x64;    // +0x64
        int          m0x68;    // +0x68
        int          m0x6C;    // +0x6C
        int          m0x70;    // +0x70
        int          m0x74;    // +0x74
        int          m0x78;    // +0x78
        int          m0x7C;    // +0x7C
        int          m0x80;    // +0x80
        Vec3<float>  m0x84;    // +0x84
        Vec3<float>  m0x90;    // +0x90
        float        m0x9C;    // +0x9C
        void        *mFood;    // +0xA0
        int          m0xA4;    // +0xA4
        int          m0xA8;    // +0xA8

    public:
        static inline const Item *totem = *(Item **)0xA3421C;
    };
}    // namespace MC3DSPluginFramework