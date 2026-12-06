#include "HealthGage.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x674790
    HealthGage::HealthGage(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y) {}

    // FUN_0x673F9C
    // +0xC
    void HealthGage::render(float tick)
    {
        reinterpret_cast<void (*)(HealthGage *, float)>(0x673F9C)(this, tick);
    }
}    // namespace MC3DSPluginFramework