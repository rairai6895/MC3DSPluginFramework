#pragma once

#include <chrono>

namespace MC3DSPluginFramework::gstd::chrono
{
    struct steady_clock
    {
        using duration   = std::chrono::nanoseconds;
        using rep        = duration::rep;
        using period     = duration::period;
        using time_point = std::chrono::time_point<steady_clock, duration>;

        static time_point now() noexcept
        {
            time_point res;
            reinterpret_cast<void (*)(time_point *)>(0x1153DC)(&res);
            return res;
        }
    };
}    // namespace MC3DSPluginFramework::gstd::chrono