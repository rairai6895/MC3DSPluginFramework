#pragma once

#include "Minecraft/src-deps/3DS/nn/os/os_CriticalSection.hpp"

namespace MC3DSPluginFramework::RakNet
{
    class SimpleMutex
    {
    public:
        // FUN_0x609864
        SimpleMutex()
        {
            Init();
        }

        // FUN_0x7C4BA8
        void Init()
        {
            mLock.Initialize();
        }

        // FUN_0x7C4BD0
        void Lock()
        {
            if (!mLock.Initialized())
                reinterpret_cast<void (*)(nn::os::CriticalSection *)>(0x13A0A4)(&mLock);

            mLock.Lock();
        }

        // FUN_0x7C4BFC
        void Unlock()
        {
            if (!mLock.Initialized())
                reinterpret_cast<void (*)(nn::os::CriticalSection *)>(0x13A0A4)(&mLock);

            mLock.Unlock();
        }

    private:
        nn::os::CriticalSection mLock;
    };
}    // namespace MC3DSPluginFramework::RakNet