#pragma once

namespace MC3DSPluginFramework
{
    inline double getRawTimeS()
    {
        return reinterpret_cast<double (*)()>(0x10F4C8)();
    }

    // FUN_0x13A468
    inline double getTimeS()
    {
        return *(double *)(0xA35988 + 0x8);
    }
}    // namespace MC3DSPluginFramework