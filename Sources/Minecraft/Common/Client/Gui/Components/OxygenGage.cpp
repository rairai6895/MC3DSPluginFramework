#include "OxygenGage.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x155018
    OxygenGage::OxygenGage(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y),
        m0x20(0),
        m0x24(0) {}

    // FUN_0x154908
    // +0x8
    void OxygenGage::tick()
    {
        reinterpret_cast<void (*)(OxygenGage *)>(0x154908)(this);
    }

    // FUN_0x154A18
    // +0xC
    void OxygenGage::render(float tick)
    {
        reinterpret_cast<void (*)(OxygenGage *, float)>(0x154A18)(this, tick);
    }

}    // namespace MC3DSPluginFramework