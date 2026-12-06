#pragma once

#include "Minecraft/Common/World/Entity/Entity.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\entity\\item\\ItemEntity.cpp"
    class ItemEntity : public Entity
    {
        USE_GAME_ALLOCATOR
    public:
        // FUN_0x155E24
        ItemEntity(BlockSource *region, const Vec3<float> &pos, const ItemInstance &itemInstance, int throwTime, char p5);

        // FUN_0x15623C
        // +0x20
        ~ItemEntity() override;

        void vFunc0x4() override;

        // FUN_0x155574
        // +0x7C
        gstd::unique_ptr<Packet> getAddPacket() override;

        // FUN_0x1550AC
        // +0x80
        void tick() override;

        void     playerTouch(Player *player) override;
        int      vFunc0x120() override;
        bool     isInvulnerableTo(const DamageSource &source) override;
        int      getEntityTypeId() const override;
        UniqueID getOwnerId() override;
        AABB     vFunc0x1E8() override;
        bool     vFunc0x240() override;
        bool     hurt(const DamageSource &source, int damage) override;
        void     readAdditionalSaveData(CompoundTag *tag) override;
        void     addAdditionalSaveData(CompoundTag *tag) override;

        void _validateItem();

    private:
        struct Counter
        {
            int         m0x0;
            ItemEntity *mEnd;
            ItemEntity *mBegin;
            int         mCount;
        };

        static inline Counter &mCounter = *(Counter *)0xA339B4;

    private:
        // 0x996C54

        ItemInstance mItemInstance;
        int          mAge;
        int          mDummyThrowTime;
        int          mThrowTime;
        int          mBobOffs;
        int          mHealth;
        int          m0xEB8;
        char         m0xEBC;
        ItemEntity  *mBack;    // +0xEC0
        ItemEntity  *mNext;    // +0xEC4
    };
}    // namespace MC3DSPluginFramework