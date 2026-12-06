#pragma once

#include "../svc/svc_Api.hpp"

namespace nn::os
{
    // FUN_0x4BA77C
    size_t GetCurrentThreadCount()
    {
        nn::Handle resourceLimit;
        Result     res = svc::GetResourceLimit(&resourceLimit, CUR_PROCESS);
        if ((res & 0x80000000) == 0)
        {
            s64 val;
            u32 name = LimitableResource::LimitableResource_Threads;
            res      = svc::GetResourceLimitCurrentValues(&val, resourceLimit, &name, 1);
            svc::CloseHandle(resourceLimit);

            if (-1 < res)
            {
                return val;
            }
        }
        return 0;
    }

    // FUN_0x4BA6F4
    size_t GetThreadCountLimit()
    {
        nn::Handle resourceLimit;
        Result     res = svc::GetResourceLimit(&resourceLimit, CUR_PROCESS);
        if ((res & 0x80000000) == 0)
        {
            s64 val;
            u32 name = LimitableResource::LimitableResource_Threads;
            res      = svc::GetResourceLimitLimitValues(&val, resourceLimit, &name, 1);
            svc::CloseHandle(resourceLimit);

            if (-1 < res)
            {
                return val;
            }
        }
        return 0;
    }
}    // namespace nn::os