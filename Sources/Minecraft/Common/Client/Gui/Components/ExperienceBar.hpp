#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class ExperienceBar : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        ExperienceBar(MinecraftGame *minecraftGame, int x, int y);
        ~ExperienceBar() override = default;

        void tick() override;
        void render(float tick) override;

    private:
        // 0x9A54B4

        float mPrev;    // +0x20
    };
}    // namespace MC3DSPluginFramework