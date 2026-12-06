#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class HorseJumpGage : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        HorseJumpGage(MinecraftGame *minecraftGame, int x, int y);
        ~HorseJumpGage() override = default;

        void render(float tick) override;

    private:
        // 0x9A0BEC
    };
}    // namespace MC3DSPluginFramework