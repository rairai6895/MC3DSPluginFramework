#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class ArmorGage : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        ArmorGage(MinecraftGame *minecraftGame, int x, int y);
        ~ArmorGage() override = default;

        void tick() override;
        void render(float tick) override;

        void update(int armorValue, int health, float absorption);

    private:
        // 0x9D0980

        float mPrevAbsorption;    // +0x20
        int   mPrevArmorValue;    // +0x24
        int   mPrevHealth;    // +0x28
    };
}    // namespace MC3DSPluginFramework