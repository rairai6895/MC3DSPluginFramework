#pragma once

#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\world/Difficulty.h"

    enum class Difficulty : int {
        Peaceful,
        Easy,
        Normal,
        Hard,
    };

    namespace DifficultyHelper
    {
        inline gstd::string asString(Difficulty difficulty)
        {
            switch (difficulty)
            {
                case Difficulty::Peaceful:
                    return "PEACEFUL";
                case Difficulty::Easy:
                    return "EASY";
                case Difficulty::Normal:
                    return "NORMAL";
                case Difficulty::Hard:
                    return "HARD";
                default:
                    ASSERT_FALSE("unknown difficulty");
                    return "UNKNOWN";
            }
        }

        inline int getMultiplier(Difficulty difficulty)
        {
            switch (difficulty)
            {
                case Difficulty::Peaceful:
                    return 0;
                case Difficulty::Easy:
                    return 1;
                case Difficulty::Normal:
                    return 2;
                case Difficulty::Hard:
                    return 3;
                default:
                    ASSERT_FALSE("unknown difficulty");
                    return 0;
            }
        }
    }    // namespace DifficultyHelper

}    // namespace MC3DSPluginFramework