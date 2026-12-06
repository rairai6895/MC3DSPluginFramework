#pragma once

#include "../Handle.hpp"

namespace nn
{

    enum LimitableResource {
        LimitableResource_Memory           = 0,
        LimitableResource_Threads          = 1,
        LimitableResource_Events           = 2,
        LimitableResource_TransferMemories = 3,
        LimitableResource_Sessions         = 4
    };

    enum ArbitrationType {
        ARBITRATION_SIGNAL                                  = 0,
        ARBITRATION_WAIT_IF_LESS_THAN                       = 1,
        ARBITRATION_DECREMENT_AND_WAIT_IF_LESS_THAN         = 2,
        ARBITRATION_WAIT_IF_LESS_THAN_TIMEOUT               = 3,
        ARBITRATION_DECREMENT_AND_WAIT_IF_LESS_THAN_TIMEOUT = 4,
    };

    namespace svc
    {

        // 0xA
        inline void SleepThread(s64 nanoseconds)
        {
            reinterpret_cast<void (*)(s64)>(0x125BCC)(nanoseconds);
        }

        inline Result CreateThread(Handle *thread, ThreadFunc entrypoint, u32 arg, u32 stack_top, s32 thread_priority, s32 processor_id)
        {
            return reinterpret_cast<Result (*)(Handle *, ThreadFunc, u32, u32, s32, s32)>(0x10F20C)(thread, entrypoint, arg, stack_top, thread_priority, processor_id);
        }

        // FUN_0x13839C
        NAKED inline Result CreateMutex(Handle *mutex, bool initialLocked)
        {
            asm volatile(
                "push {r0}      \n"
                "svc 0x13       \n"
                "ldr r2, [sp]   \n"
                "str r1, [r2]   \n"
                "add sp, sp, #4 \n"
                "bx lr          \n"
            );
        }

        // 0x22
        inline Result ArbitrateAddress(Handle arbiter, u32 addr, ArbitrationType type, s32 value, s64 nanoseconds)
        {
            return reinterpret_cast<Result (*)(Handle, u32, ArbitrationType, s32, s64)>(0x125BA8)(arbiter, addr, type, value, nanoseconds);
        }

        NAKED inline Result CloseHandle(Handle handle)
        {
            asm volatile(
                "svc 0x23   \n"
                "bx lr      \n"
            );
        }

        NAKED inline Result WaitSynchronization1(Handle handle, s64 timeout)
        {
            asm volatile(
                "svc 0x24   \n"
                "bx lr      \n"
            );
        }

        NAKED inline Result SendSyncRequest(Handle handle)
        {
            asm volatile(
                "svc 0x32   \n"
                "bx lr      \n"
            );
        }

        // FUN_0x106610
        NAKED inline Result GetResourceLimit(Handle *resourceLimit, Handle process)
        {
            asm volatile(
                "push {r0}\n"
                "svc 0x38\n"
                "ldr r2, [sp]\n"
                "str r1, [r2]\n"
                "add sp, sp, #4\n"
                "bx lr\n"
            );
        }

        NAKED inline Result GetResourceLimitLimitValues(s64 *values, Handle resourceLimit, const u32 *names, s32 nameCount)
        {
            asm volatile(
                "svc 0x39\n"
                "bx lr\n"
            );
        }

        NAKED inline Result GetResourceLimitCurrentValues(s64 *values, Handle resourceLimit, const u32 *names, s32 nameCount)
        {
            asm volatile(
                "svc 0x3A\n"
                "bx lr\n"
            );
        }
    }    // namespace svc

}    // namespace nn