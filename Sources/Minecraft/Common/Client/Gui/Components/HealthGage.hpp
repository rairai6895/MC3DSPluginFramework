#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class HealthGage : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        HealthGage(MinecraftGame *minecraftGame, int x, int y);
        ~HealthGage() override = default;

        void render(float tick) override;

    private:
        // 0x9D46A8
    };
}    // namespace MC3DSPluginFramework