#pragma once

#include "../HudComponent.hpp"

namespace MC3DSPluginFramework
{
    class ArmorGage_Fix : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        ArmorGage_Fix(MinecraftGame *minecraftGame, int x, int y);
        ~ArmorGage_Fix() override = default;

        void tick() override;
        void render(float tick) override;

        void update(int armorValue);

    private:
        int mPrevArmorValue;
    };
}    // namespace MC3DSPluginFramework