#pragma once

#include "Minecraft/gstd/gstd_string.hpp"

namespace nn::fslow
{
    struct LowPath
    {
        LowPath(const wchar_t *p)
        {
            path = p;
            while (*(path++) != L':')
            {
            }

            size = (MC3DSPluginFramework::gstd::wcslen(path) + 1) * sizeof(wchar_t);
            m0x0 = 4;
        }

        int            m0x0;
        const wchar_t *path;
        int            size;
    };
}    // namespace nn::fslow