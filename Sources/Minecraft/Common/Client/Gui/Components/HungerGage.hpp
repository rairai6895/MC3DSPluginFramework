#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class HungerGage : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        HungerGage(MinecraftGame *minecraftGame, int x, int y);
        ~HungerGage() override = default;

        void tick() override;
        void render(float tick) override;

    private:
        // 0x9D46F8
    };
}    // namespace MC3DSPluginFramework