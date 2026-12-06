#pragma once

#include "Minecraft/Other/RuntimeFunctions.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Nibble.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\chunk\\SubChunkBrightnessStorage.cpp"
    class SubChunkBrightnessStorage
    {
    public:
        SubChunkBrightnessStorage()
        {
            Runtime::__aeabi_memclr(this, sizeof(SubChunkBrightnessStorage));
        }

        void set(u16 index, u8 val)
        {
            m0x0[index].b = val;
        }

    private:
        Nibble m0x0[16 * 16 * 16];
    };
}    // namespace MC3DSPluginFramework