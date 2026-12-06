#pragma once

#include "Minecraft/src-deps/3DS/nn/svc/svc_Api.hpp"

namespace MC3DSPluginFramework::RakNet
{
    // FUN_0x14D108
    void RakSleep(int ms)
    {
        nn::svc::SleepThread(1000000 * ms);
    }
}    // namespace MC3DSPluginFramework::RakNet