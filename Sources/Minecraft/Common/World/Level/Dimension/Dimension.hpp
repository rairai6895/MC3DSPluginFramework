#pragma once

#include "../LevelListener.hpp"
#include "../RuntimeLightingManager.hpp"
#include "../SavedData/SavedData.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class Level;
    class Entity;
    class Packet;
    class Player;

    class Dimension : public LevelListener, public SavedData
    {
    public:
        int getId() const
        {
            return m0x80;
        }

        Level *getLevel()
        {
            return mLevel;
        }

        void sendPacketForPosition(const BlockPos &pos, const Packet &packet, Player *except);
        void addBlockToLighting(const BlockPos &pos);

    public:
        ~Dimension() override;

        // FUN_0x66C460
        // +0x14
        void onBlockChanged(BlockSource &source, const BlockPos &pos, BlockData newData, BlockData oldData, char updateFlags, Entity *e) override;

        // FUN_0x66BAFC
        // +0x28
        void onBlockEvent(BlockSource &source, int x, int y, int z, int, int) override;

        // FUN_0x66bF7C
        // +0x44
        void onNewChunkFor(Entity *e, LevelChunk *lc) override;

        // FUN_0x66D08C
        // +0x50
        void onLevelDestruction() override
        {
            return;
        }

        // FUN_0x66D6CC
        virtual void vFunc0x70();

        // FUN_0x66E2D4
        virtual void vFunc0x74();

        // FUN_0x66BCE0
        virtual void vFunc0x78();

        // FUN_0x66CB68
        virtual void vFunc0x7C();

        // FUN_0x739804
        virtual int vFunc0x80()
        {
            return 1;
        }

        virtual void vFunc0x84() = delete;

        // FUN_0x739390
        virtual void vFunc0x88();

        // FUN_0x73980C
        virtual float vFunc0x8C()
        {
            return 1.f;
        }

        virtual void vFunc0x90() = delete;
        virtual void vFunc0x94() = delete;

        // FUN_0x73965C
        virtual int vFunc0x98()
        {
            return 0;
        }

        // FUN_0x739388
        // +0x9C
        virtual bool canUseBed()
        {
            return true;
        }

        virtual void vFunc0xA0() = delete;

        // FUN_0x7393E0
        virtual void vFunc0xA4();

        // FUN_0x7397FC
        virtual int vFunc0xA8()
        {
            return 0;
        }

        virtual void vFunc0xAC() = delete;

        // FUN_0x66D080
        virtual float vFunc0xB0()
        {
            return 0.03125f;
        }

        virtual void vFunc0xB4() = 0;

        // FUN_0x739844
        virtual int vFunc0xB8()
        {
            return 1;
        }

        // FUN_0x739830
        virtual void vFunc0xBC();

        // FUN_0x739818
        virtual Vec3<float> vFunc0xC0(Vec3<float> &v)
        {
            return v;
        }

        // FUN_0x66DB58
        virtual void vFunc0xC4();

        // FUN_0x66DFD0
        virtual void vFunc0xC8();

        // FUN_0x66C2DC
        // +0xCC
        virtual void sendBroadcast(const Packet &packet, Player *except);

        // FUN_0x739584
        virtual void vFunc0xD0();

    private:
        // 0x9D38A4
        Level                        *mLevel;    // +0x10
        u16                           m0x14;
        gstd::unique_ptr<Level *>     m0x18;
        int                           m0x1C;
        int                           m0x20;
        int                           m0x24;
        unknown_map_t                 m0x28;
        RecursiveLock                 m0x44;
        BlockSource                  *mRegion;    // +0x50
        int                           m0x54;
        int                           m0x58;
        int                           m0x5C;
        int                           m0x60;
        int                           m0x64;
        int                           m0x68;
        int                           m0x6C;
        int                           m0x70;
        int                           m0x74;
        int                           m0x78;
        u8                            m0x7C;
        u8                            m0x7D;
        int                           m0x80;
        u8                            m0x84;
        u8                            mHasCeiling;    // +0x85
        u8                            m0x86;
        u8                            m0x87;
        u16                           m0x88;
        float                         m0x8C;
        float                         m0x90;
        float                         m0x94;
        float                         m0x98;
        float                         m0x9C;
        float                         m0xA0;
        float                         m0xA4;
        float                         m0xA8;
        float                         m0xAC;
        float                         m0xB0;
        float                         m0xB4;
        float                         m0xB8;
        float                         m0xBC;
        float                         m0xC0;
        float                         m0xC4;
        float                         m0xC8;
        gstd::unique_ptr<unknown_t<>> m0xCC;
        gstd::unique_ptr<unknown_t<>> m0xD0;
        gstd::unique_ptr<unknown_t<>> m0xD4;
        gstd::unique_ptr<unknown_t<>> mCircuitSystem;    // +0xD8
        int                           m0xDC;
        int                           m0xE0;
        unknown_map_t                 m0xE4;
        unknown_map_t                 m0x100;
        unknown_map_t                 m0x11C;
        int                           m0x138;

    public:
        gstd::unique_ptr<RuntimeLightingManager> mRuntimeLightingManager;    // +0x13C
    };
}    // namespace MC3DSPluginFramework