#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class Crosshair : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        Crosshair(MinecraftGame *minecraftGame, int x, int y);
        ~Crosshair() override = default;    // FUN_0x673F2C

        void render(float tick) override;

    private:
        // 0x9D4688

        MaterialPtr mMat;    // +0x20
    };
}    // namespace MC3DSPluginFramework