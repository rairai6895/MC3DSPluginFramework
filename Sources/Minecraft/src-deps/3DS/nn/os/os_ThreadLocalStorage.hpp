#pragma once

#include <types.h>

namespace nn::os
{
    inline u32 *GetThreadLocalStorage()
    {
        u32 *ret;
        __asm__("mrc p15, 0, %[data], c13, c0, 3" : [data] "=r"(ret));
        return ret;
    }

    inline u32 *GetIpcCommandBuffer()
    {
        return reinterpret_cast<u32 *>(GetThreadLocalStorage() + 0x80 / sizeof(u32));
    }

    inline u32 *GetIpcStaticBuffers()
    {
        return reinterpret_cast<u32 *>(GetThreadLocalStorage() + 0x180 / sizeof(u32));
    }
}    // namespace nn::os