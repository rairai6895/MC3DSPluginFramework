#pragma once

#include "os_AutoStackManager.hpp"

namespace nn::os
{
    class DefaultAutoStackManager : public AutoStackManager
    {
    public:
        virtual ~DefaultAutoStackManager();
        void *Construct(size_t stackSize) override;
        void  Destruct(void *stackBottom, bool isError) override;

    private:
        // 0x98E240

        Mutex mMutex;    // +0x4
        bool  mIsMutexInitialized;    // +0x8

        u32 mFreeStack[129];
    };
}    // namespace nn::os