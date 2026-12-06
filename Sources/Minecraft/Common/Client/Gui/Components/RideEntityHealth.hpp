#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class RideEntityHealth : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        RideEntityHealth(MinecraftGame *minecraftGame, int x, int y);
        ~RideEntityHealth() override = default;

        void render(float tick) override;

    private:
        // 0x9AA99C
    };
}    // namespace MC3DSPluginFramework