#pragma once

#include "Minecraft/src-deps/3DS/nn/os/CTR/detail/detail_Api.hpp"
#include "Minecraft/src-deps/3DS/nn/os/os_Thread.hpp"

namespace MC3DSPluginFramework::RakNet
{
    class RakPeer;

    class RakThread
    {
    public:
        // FUN_0x7E3494
        static void Copy(const void *src, void *dst)
        {
            *reinterpret_cast<u32 *>(dst) = *reinterpret_cast<const u32 *>(src);
        }

        // FUN_0x12531C
        static void Destroy(void *param)
        {
            return;
        }

        // FUN_0x125310
        static void Invoke(void (*f)(u32), const void *param)
        {
            f(*reinterpret_cast<const u32 *>(param));
        }

        static int ConvertPriority(int p)
        {
            if (p <= -16)
                return 0;
            if (p <= -6)
                return 10;
            if (p < 6)
                return p + 16;    // -5..5 -> 11..21
            if (p < 16)
                return 22;
            return 31;
        }

        // FUN_0x61E070
        // 戻り値: 0 = 成功、1 = 失敗(公開版 RakThread::Create と同じ規約)
        static u32 Create(nn::os::Thread *thread, void *(*func)(void *), void *arg, int priority)
        {
            const int prio = ConvertPriority(priority);

            // 元のコードにある GetCurrentThreadCount / GetThreadCountLimit は戻り値が使われていないので省略

            nn::os::Thread::TypeInfo typeInfo;
            typeInfo.size    = 4;
            typeInfo.copy    = RakThread::Copy;
            typeInfo.destroy = RakThread::Destroy;
            typeInfo.invoke  = RakThread::Invoke;

            u32 res = thread->TryInitializeAndStartImplUsingAutoStack(typeInfo, reinterpret_cast<void (*)(u32)>(func), &arg, 0x20000 /*128KB*/, prio, -2 /*既定コア*/);

            // 失敗かつモジュール3以外は致命的エラー扱い
            if ((res & 0x80000000) != 0 && ((res << 5) >> 26) != 3)
                nn::os::CTR::detail::HandleInternalError(res);

            return res >> 31;    // 失敗なら1
        }

    private:
    };
}    // namespace MC3DSPluginFramework::RakNet