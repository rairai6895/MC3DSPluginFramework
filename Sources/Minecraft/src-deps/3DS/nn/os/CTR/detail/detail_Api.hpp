#pragma once

#include "../../../Handle.hpp"
#include "../../../svc/svc_Api.hpp"

namespace nn::os::CTR::detail
{
    inline void HandleInternalError(Result result)
    {
        reinterpret_cast<void (*)(Result)>(0x1233F8)(result);
    }

}    // namespace nn::os::CTR::detail