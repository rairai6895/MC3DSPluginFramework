#pragma once

#include "Minecraft/common/Logger.hpp"

namespace MC3DSPluginFramework::Util
{
    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\util/range.h
    template <typename T, int STEP = 1>
    struct Range
    {
        T mBeginIDX;
        T mEndIDX;

        Range(T beginIDX, T endIDX) :
            mBeginIDX(beginIDX),
            mEndIDX(endIDX)
        {
            ASSERT((STEP > 0 && beginIDX <= endIDX) || (STEP < 0 && beginIDX >= endIDX), "Malformed iterator");
        }
    };

    // FUN_0x7D177C
    template <int STEP = 1>
    Range<int> rangef(float begin, float end)
    {
        return Range<int>(begin, end);
    }

}    // namespace MC3DSPluginFramework::Util