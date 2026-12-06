#pragma once

#include "Minecraft/src-deps/3DS/nn/fnd/detail/detail_atomic.hpp"

namespace MC3DSPluginFramework::RakNet
{
    struct LocklessUint32_t
    {
        // FUN_0x7C4B48
        u32 Increment()
        {
            u32 old = val.AtomicFetchAdd(1);
            __atomic_thread_fence(__ATOMIC_SEQ_CST);
            return old;
        }

        // FUN_0x7C4B78
        u32 Decrement()
        {
            u32 old = val.AtomicFetchSub(1);
            __atomic_thread_fence(__ATOMIC_SEQ_CST);
            return old;
        }

    private:
        nn::fnd::detail_atomic::AtomicImpl<u32> val;
    };
}    // namespace MC3DSPluginFramework::RakNet