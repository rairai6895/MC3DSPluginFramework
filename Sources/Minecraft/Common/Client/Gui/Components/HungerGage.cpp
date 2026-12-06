#include "HungerGage.hpp"

namespace MC3DSPluginFramework
{

    // FUN_0x675410
    HungerGage::HungerGage(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y) {}

    // FUN_0x674D94
    // +0x8
    void HungerGage::tick()
    {
        ++mTick;
    }

    // FUN_0x674DA4
    // +0xC
    void HungerGage::render(float tick)
    {
        reinterpret_cast<void (*)(HungerGage *, float)>(0x674DA4)(this, tick);
    }
}    // namespace MC3DSPluginFramework