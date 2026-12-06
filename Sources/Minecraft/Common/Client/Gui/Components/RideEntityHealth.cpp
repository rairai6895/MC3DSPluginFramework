#include "RideEntityHealth.hpp"

namespace MC3DSPluginFramework
{
    RideEntityHealth::RideEntityHealth(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y) {}

    // FUN_0x267BB4
    // +0xC
    void RideEntityHealth::render(float tick)
    {
        reinterpret_cast<void (*)(RideEntityHealth *, float)>(0x267BB4)(this, tick);
    }
}    // namespace MC3DSPluginFramework