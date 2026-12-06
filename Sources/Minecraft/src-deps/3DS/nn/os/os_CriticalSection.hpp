#pragma once

#include "os_SimpleLock.hpp"
#include "os_ThreadLocalStorage.hpp"

namespace nn::os
{
    class CriticalSection
    {
    public:
        CriticalSection() :
            mOwner(0), mLockCount(-1) {}

        struct InitializeTag
        {
        };
        explicit CriticalSection(InitializeTag) { Initialize(); }

        bool Initialized() const
        {
            return mLock.Initialized();
        }

        void Initialize()
        {
            mLock.Initialize();
            mOwner     = 0;
            mLockCount = 0;
        }

        void Unlock()
        {
            mLockCount--;

            if (mLockCount != 0)
                return;

            mOwner = 0;
            mLock.Unlock();
        }

        void Lock()
        {
            u32 tls = (u32)GetThreadLocalStorage();

            if (mOwner != tls)
            {
                mLock.Lock();
                mOwner = tls;
            }

            mLockCount++;
        }

        bool isLocked()
        {
            return mOwner != 0;
        }

    private:
        SimpleLock mLock;
        u32        mOwner;
        u32        mLockCount;
    };
}    // namespace nn::os