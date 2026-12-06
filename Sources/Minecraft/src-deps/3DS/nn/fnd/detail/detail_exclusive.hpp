#pragma once

#include <types.h>

namespace nn::fnd::detail
{
    inline s32 LoadExclusive(s32 *addr)
    {
        s32 val;
        __asm__ __volatile__("ldrex %[val], %[addr]" : [val] "=r"(val) : [addr] "Q"(*addr));
        return val;
    }

    inline bool StoreExclusive(s32 *addr, s32 val)
    {
        bool res;
        __asm__ __volatile__("strex %[res], %[val], %[addr]" : [res] "=&r"(res) : [val] "r"(val), [addr] "Q"(*addr));
        return res;
    }

    inline u32 LoadExclusive(u32 *addr)
    {
        u32 val;
        __asm__ __volatile__("ldrex %[val], %[addr]" : [val] "=r"(val) : [addr] "Q"(*addr));
        return val;
    }

    inline bool StoreExclusive(u32 *addr, u32 val)
    {
        bool res;
        __asm__ __volatile__("strex %[res], %[val], %[addr]" : [res] "=&r"(res) : [val] "r"(val), [addr] "Q"(*addr));
        return res;
    }
}    // namespace nn::fnd::detail