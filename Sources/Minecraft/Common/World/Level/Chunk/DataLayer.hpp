#pragma once

#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Nibble.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\world/level/chunk/DataLayer.h"
    template <size_t size>
    class DataLayer
    {
    public:
        void set(size_t index, u8 val)
        {
            ASSERT(val <= 0xf, "Causing a mData overflow. Please handle this overflow explicitly with 'mData & 0xf' if this is intended");
            size_t  idx                 = index >> 1;
            Nibble &data                = mData[idx];
            (idx & 1 ? data.b : data.a) = val & 0xF;
        }

        u8 get(size_t index)
        {
            size_t  idx  = index >> 1;
            Nibble &data = mData[idx];
            return idx & 1 ? data.b : data.a;
        }

    private:
        Nibble mData[size / 2];
    };
}    // namespace MC3DSPluginFramework