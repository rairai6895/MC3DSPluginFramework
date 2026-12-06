#pragma once

namespace MC3DSPluginFramework::RakNet
{
    struct alignas(8) RakNetStatistics
    {
        char field[0xE0];
    };
}    // namespace MC3DSPluginFramework::RakNet