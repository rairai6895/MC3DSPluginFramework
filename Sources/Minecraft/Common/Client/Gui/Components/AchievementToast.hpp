#pragma once

#include "../HudComponent.hpp"
#include "NinePatch.hpp"

namespace MC3DSPluginFramework
{
    class HudScreen;

    class AchievementToast : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        AchievementToast(HudScreen &hudScreen, MinecraftGame *minecraftGame, int p3, float p4);
        ~AchievementToast() override = default;

        void tick() override;
        void render(float tick) override;

    private:
        void FUN_005d57f0();
        void FUN_005d53a8();

    private:
        // 0x9CACE0

        gstd::string                     m0x20;
        gstd::string                     m0x24;
        int                              m0x28;
        gstd::string                     m0x2C;
        int                              m0x30;
        HudScreen                       *mHudScreen;    // +0x34
        gstd::unique_ptr<NinePatchLayer> m0x38;
        int                              m0x3C;
        float                            m0x40;
        u8                               m0x44;
        u8                               m0x45;
        float                            m0x48;
        float                            m0x4C;
        float                            m0x50;
        float                            m0x54;
        int                              mIsKorean;
    };
}    // namespace MC3DSPluginFramework