#pragma once

#include <types.h>

namespace nn::err::CTR
{
    inline u32 GetCurrentAddress()
    {
        u32 address;
        __asm__ __volatile__("mov %0, pc" : "=r"(address));
        return address;
    }

    inline void ThrowFatalErrAll(Result result, u32 address)
    {
        reinterpret_cast<void (*)(Result, u32)>(0x129EA0)(result, address);
    }
}    // namespace nn::err::CTR