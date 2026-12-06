#include "HorseJumpGage.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x1CB3E0
    HorseJumpGage::HorseJumpGage(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y) {}

    // FUN_0x1CB118
    // +0xC
    void HorseJumpGage::render(float tick)
    {
        reinterpret_cast<void (*)(HorseJumpGage *, float)>(0x1CB118)(this, tick);
    }
}    // namespace MC3DSPluginFramework