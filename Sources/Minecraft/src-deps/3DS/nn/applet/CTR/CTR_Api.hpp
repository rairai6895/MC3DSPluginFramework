#pragma once

#include "detail/detail_Api.hpp"

namespace nn::applet::CTR
{
    inline Result SetApplicationCpuTimeLimit(u32 percent)
    {
        return detail::SetApplicationCpuTimeLimit(1, percent);
    }
}    // namespace nn::applet::CTR