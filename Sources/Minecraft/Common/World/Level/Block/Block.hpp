#pragma once

#include "../BlockEntity/BlockEntity.hpp"
#include "../BlockPos.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class BlockSource;
    class Material;
    class BlockPos;
    class Player;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\block\\Block.cpp"
    class Block
    {
        USE_GAME_ALLOCATOR
    public:
        static inline Block **mBlocks       = (Block **)0xB10520;
        static inline bool   *mTransparents = (bool *)0xB10020;

        Block(gstd::string name, u8 id, Material *material)
        {
            reinterpret_cast<void (*)(Block *, gstd::string, u8, Material *)>(0x5BDA9C)(this, name, id, material);
        }

        virtual ~Block();

        // FUN_0x71F974
        virtual void vFunc0x8()
        {
            return;
        }

        // FUN_0x71EC98
        virtual void vFunc0xC();

        // FUN_0x71EEC0
        virtual bool vFunc0x10()
        {
            return mTransparents[mID];
        }

        virtual void vFunc0x14() = delete;

        // FUN_0x71F010
        virtual Vec3<float> vFunc0x18(const BlockPos &pos)
        {
            return Vec3<float>(pos);
        }

        // FUN_0x71FD1C
        virtual void vFunc0x1C();

        // FUN_0x71FC68
        virtual void vFunc0x20();

        // FUN_0x71EDA8
        virtual void vFunc0x24();

        // FUN_0x71EB9C
        virtual void vFunc0x28();

        // FUN_0x71ED34
        virtual void vFunc0x2C();

        // FUN_0x71DF34
        virtual int vFunc0x30()
        {
            return 0;
        }

        // FUN_0x71EA3C
        virtual void vFunc0x34();

        // FUN_0x71E9B8
        virtual void vFunc0x38();

        // FUN_0x71EE50
        virtual void vFunc0x3C();

        // FUN_0x71E9C0
        virtual void vFunc0x40();

        virtual void vFunc0x44() = delete;

        // FUN_0x71E0B0
        virtual void vFunc0x48();

        // FUN_0x71E0B8
        virtual void vFunc0x4C();

        // FUN_0x71DF3C
        virtual void vFunc0x50();

        // FUN_0x71EE70
        virtual bool vFunc0x54();

        // FUN_0x71E688
        virtual void vFunc0x58();

        virtual void vFunc0x5C() = delete;

        // FUN_0x71E9A8
        virtual void vFunc0x60();

        // FUN_0x71F02C
        virtual void vFunc0x64();

        // FUN_0x71F034
        virtual void vFunc0x68();

        // FUN_0x71DE70
        virtual void vFunc0x6C();

        // FUN_0x71E0A0
        virtual void vFunc0x70();

        // FUN_0x71E994
        virtual void vFunc0x74();

        // FUN_0x71FD88
        virtual void vFunc0x78();

        // FUN_0x71FD18
        virtual void vFunc0x7C();

        // FUN_0x71FEF0
        virtual void vFunc0x80();

        // FUN_0x71DE7C
        virtual void vFunc0x84();

        // FUN_0x71FF2C
        virtual void vFunc0x88();

        // FUN_0x71FE48
        virtual void vFunc0x8C();

        // FUN_0x71EA20
        virtual void vFunc0x90();

        // FUN_0x71EA44
        virtual void vFunc0x94();

        // FUN_0x71F990
        virtual void vFunc0x98();

        // FUN_0x71EFB4
        virtual void vFunc0x9C();

        // FUN_0x71FE58
        virtual void vFunc0xA0();

        // FUN_0x71EEB0
        virtual void vFunc0xA4();

        // FUN_0x71F03C
        virtual void vFunc0xA8();

        // FUN_0x71E0C0
        virtual void vFunc0xAC();

        // FUN_0x71EFF8
        virtual void vFunc0xB0();

        // FUN_0x71FD0C
        virtual void vFunc0xB4();

        // FUN_0x71FD00
        virtual void vFunc0xB8();

        // FUN_0x71FE3C
        virtual void vFunc0xBC();

        // FUN_0x71FDAC
        virtual void vFunc0xC0();

        // FUN_0x71DE74
        virtual void vFunc0xC4();

        // FUN_0x71DE80
        virtual void vFunc0xC8();

        // FUN_0x71EE58
        virtual void vFunc0xCC();

        // FUN_0x71FC64
        virtual void vFunc0xD0();

        virtual bool setPlacedBlockState(Entity *e, const BlockPos &pos, DataID data);

        // FUN_0x71F090
        virtual void vFunc0xD8();

        // FUN_0x71EA1C
        virtual void vFunc0xDC();

        // FUN_0x71E2AC
        virtual void vFunc0xE0();

        // FUN_0x71DF1C
        virtual void vFunc0xE4();

        // FUN_0x71EA34
        virtual void vFunc0xE8();

        // FUN_0x71E45C
        virtual void vFunc0xEC();

        // FUN_0x71E690
        virtual void vFunc0xF0();

        virtual void vFunc0xF4() = delete;

        // FUN_0x71F008
        virtual void vFunc0xF8();

        // FUN_0x71F0A0
        virtual void vFunc0xFC();

        // FUN_0x71F098
        virtual void vFunc0x100();

        // FUN_0x71F000
        virtual void vFunc0x104();

        // FUN_0x71DF00
        virtual void vFunc0x108();

        // FUN_0x71E0A8
        virtual void vFunc0x10C();

        // FUN_0x71F978
        virtual bool vFunc0x110(Entity *e, const BlockPos &pos);

        // FUN_0x71EE4C
        virtual void vFunc0x114();

        // FUN_0x71E09C
        virtual void vFunc0x118();

        // FUN_0x71E2EC
        // +0x11C
        virtual void playerDestroy(Player &player, const BlockPos &pos, int data);

        // FUN_0x71DE60
        virtual void vFunc0x120();

        // FUN_0x71ED2C
        virtual void vFunc0x124();

        // FUN_0x71E468
        virtual void vFunc0x128();

        // FUN_0x71E0C8
        virtual void vFunc0x12C(BlockSource &, const BlockPos &, int, int);

        // FUN_0x71E11C
        virtual void vFunc0x130();

        virtual void vFunc0x134() = delete;

        // FUN_0x71DF08
        virtual void vFunc0x138();

        // FUN_0x71ED98
        virtual void vFunc0x13C();

        // FUN_0x71EE14
        virtual void vFunc0x140();

        // FUN_0x71EA2C
        virtual void vFunc0x144();

        // FUN_0x71EEB8
        virtual void vFunc0x148();

        // FUN_0x71EEA0
        virtual void vFunc0x14C();

        // FUN_0x71EA48
        virtual void vFunc0x150();

        // FUN_0x71E478
        virtual void vFunc0x154();

        // FUN_0x71EED8
        virtual void vFunc0x158();

        // FUN_0x71FDA0
        // +0x15C
        virtual int vFunc0x15C(int)
        {
            return 0xFFFFFFFF;
        }

        // FUN_0x71FD90
        virtual void vFunc0x160();

        // FUN_0x71FD98
        virtual void vFunc0x164();

        // FUN_0x71EE90
        virtual void vFunc0x168();

        // FUN_0x71E680
        virtual void vFunc0x16C();

        // FUN_0x5BD85C
        virtual void vFunc0x170();

        // FUN_0x71E480
        virtual void vFunc0x174();

        // FUN_0x71EFBC
        virtual void vFunc0x178();

        // FUN_0x71E62C
        virtual void vFunc0x17C();

        // FUN_0x71E668
        virtual void vFunc0x180();

        // FUN_0x71DE68
        virtual void vFunc0x184();

        // FUN_0x71E114
        virtual void vFunc0x188();

        // FUN_0x71DEFC
        virtual void vFunc0x18C();

        // FUN_0x5BDA08
        virtual void vFunc0x190();

        // FUN_0x71EA24
        virtual void vFunc0x194();

        // FUN_0x71F050
        virtual void vFunc0x198();

        virtual void vFunc0x19C() = delete;

        // FUN_0x5BD67C
        virtual void vFunc0x1A0();

        // FUN_0x5BD620
        virtual void vFunc0x1A4();

        // FUN_0x5BD6AC
        virtual void vFunc0x1A8();

        // FUN_0x5BD668
        virtual void vFunc0x1AC();

        // FUN_0x5BD640
        virtual void vFunc0x1B0();

        virtual void vFunc0x1B4() = delete;

        // FUN_0x5BD69C
        virtual void vFunc0x1B8();

        // FUN_0x5BD314
        virtual void vFunc0x1BC();

        // FUN_0x5BD33C
        virtual void vFunc0x1C0();

        // FUN_0x5BD328
        virtual void vFunc0x1C4();

        // FUN_0x5BD5F0
        virtual void vFunc0x1C8();

        // FUN_0x5BD614
        virtual void vFunc0x1CC();

        // FUN_0x5BD638
        virtual void vFunc0x1D0();

        // FUN_0x71F088
        virtual void vFunc0x1D4();

    public:
        static void registerBlock()
        {
            reinterpret_cast<void (*)()>(0x5A0DA0)();
        }

        static Block *lookupByName(gstd::string name)
        {
            return reinterpret_cast<Block *(*)(gstd::string)>(0x5BD34C)(name);
        }

        u8 getId() const
        {
            return mID;
        }

        gstd::string getTileName() const
        {
            return mDescriptionId;
        }

        gstd::string getName() const
        {
            return mName;
        }

        int getShape() const
        {
            return mShape;
        }

        // FUN_0x71F980
        bool isType(const Block *type) const
        {
            return this == type;
        }

        void scheduleTick(BlockSource *bs, const BlockPos &pos, const Block &target, u32 tick)
        {
            reinterpret_cast<bool (*)(Block *, BlockSource *, const BlockPos &, const Block &, u32)>(0x6953EC)(this, bs, pos, target, tick);
        }

        void scheduleNeighborTick(BlockSource *bs, const BlockPos &pos);

        // FUN_0x71FCEC
        bool isTransparent() const
        {
            return mTransparents[mID];
        }

        // FUN_0x71E670
        bool hasBlockEntity() const
        {
            return mBlockEntityType != BlockEntityType::None;
        }

    public:
        // size 0x274
        // u32 mVtable;    // +0x118 = entityInside(Block*,BlockSource*,Vec3_Int, Entity*)

        u8              mID;    // +0x4
        gstd::string    mDescriptionId;    // +0x8
        gstd::string    mName;    // +0xC
        int             mUnk1;    // +0x10
        int             mShape;    // +0x14
        BlockEntityType mBlockEntityType;    // +0x18
        u8              mUnk3;    // +0x1C
        float           mUnk4;    // +0x20
        int             mUnk5;    // +0x24
        char            mUnk6;    // +0x28
        int             m0x2C;    // +0x2C
        Material       *mMaterial;    // +0x30
        int             m0x34;    // +0x34
        int             m0x38;    // +0x38
        int             m0x3C;    // +0x3C
        int             m0x40;    // +0x40
        float           m0x44;    // +0x44
        int             m0x48;    // +0x48
        int             m0x4C;    // +0x4C
        float           mDestroySpeed;    // +0x50
        // ...
    };
}    // namespace MC3DSPluginFramework