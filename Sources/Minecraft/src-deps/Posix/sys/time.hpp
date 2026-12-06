#pragma once

#include <sys/_timeval.h>

namespace MC3DSPluginFramework
{
    int gettimeofday(timeval *__p, void *__tz)
    {
        return reinterpret_cast<int (*)(timeval *, void *)>(0x118F7C)(__p, __tz);
    }
}    // namespace MC3DSPluginFramework