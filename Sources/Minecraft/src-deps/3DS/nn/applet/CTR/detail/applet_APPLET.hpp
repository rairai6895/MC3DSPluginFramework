#pragma once

#include "../../../Handle.hpp"
#include "../../../os/CTR/detail/detail_Api.hpp"
#include "../../../svc/svc_Api.hpp"

namespace nn::applet::CTR::detail::APPLET
{
    inline Result SetApplicationCpuTimeLimit(u32 fixed, u32 percent)
    {
        return reinterpret_cast<Result (*)(u32, u32)>(0x1143D8)(fixed, percent);
    }
}    // namespace nn::applet::CTR::detail::APPLET