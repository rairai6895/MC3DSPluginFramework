#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class OxygenGage : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        OxygenGage(MinecraftGame *minecraftGame, int x, int y);
        ~OxygenGage() override = default;

        // FUN_0x154908
        // +0x8
        void tick() override;

        // FUN_0x154A18
        // +0xC
        void render(float tick) override;

    private:
        // 0x996C34

        int m0x20;
        int m0x24;
    };
}    // namespace MC3DSPluginFramework