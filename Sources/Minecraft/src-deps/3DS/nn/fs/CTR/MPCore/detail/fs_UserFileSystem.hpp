#pragma once

#include <types.h>

namespace nn::fs::CTR::MPCore::detail
{
    class UserFileSystem
    {
    public:
        // FUN_0x11B0C0
        static Result TryGetFileSize(s64 *size)
        {
            return reinterpret_cast<Result (*)(s64 *)>(0x11B0C0)(size);
        }

    private:
    };
}    // namespace nn::fs::CTR::MPCore::detail
