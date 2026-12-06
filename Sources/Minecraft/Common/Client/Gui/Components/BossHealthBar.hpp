#pragma once

#include "../HudComponent.hpp"
#include "Minecraft/Common/World/Level/BossEventListener.hpp"

namespace MC3DSPluginFramework
{
    class BossHealthBar : public HudComponent, public BossEventListener
    {
        USE_GAME_ALLOCATOR
    public:
        BossHealthBar(MinecraftGame *minecraftGame, int x, int y);
        ~BossHealthBar() override;

        void tick() override;
        void render(float tick) override;
        void onBossEvent(int eventType, Entity *boss, u64 bossUniqueId) override;

        void FUN_0021dc44(u64 uniqueId);

    private:
        // 0x9A547C
        // 0x9A54A0

        LocalPlayer *mPlayer;    // +0x24
        float        mAmount;    // +0x28
        gstd::string mDisplayName;    // +0x2C
        int          mTextWidth;    // +0x30
        int          mBaseY;    // +0x34
        u8           mHasBoss;    // +0x38
        bool         mHasWither;    // +0x39
        bool         mHasEnderDragon;    // +0x3A
        u64          mWitherUniqueId;    // +0x40
        u64          mEnderDragonUniqueID;    // +0x48
    };
}    // namespace MC3DSPluginFramework