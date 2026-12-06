#pragma once

#include <types.h>

namespace MC3DSPluginFramework::RakNet
{
    using TimeUS = u64;

    inline TimeUS GetTimeUS()
    {
        return reinterpret_cast<TimeUS (*)()>(0x61DA70)();
    }
}    // namespace MC3DSPluginFramework::RakNet