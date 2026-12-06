#pragma once

#include "Minecraft/Common/World/Level/Block/BlockData.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class Player;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\Events\\MinecraftEventing.cpp"
    class MinecraftEventing
    {
        USE_GAME_ALLOCATOR
    public:
        // FUN_0x3690D4
        ~MinecraftEventing();

        static void fireEventPlayerTeleported(Player *player, float metersTravelled, int teleportationCause, int teleportationItem)
        {
            reinterpret_cast<void (*)(Player *, float, int, int)>(0x36799C)(player, metersTravelled, teleportationCause, teleportationItem);
        }

        static void fireEventBlockBroken(Player *player, const BlockData &blockdata, int p3)
        {
            reinterpret_cast<void (*)(Player *, const BlockData &, int)>(0x364F58)(player, blockdata, p3);
        }

    private:
        char field[0x48];
    };
}    // namespace MC3DSPluginFramework