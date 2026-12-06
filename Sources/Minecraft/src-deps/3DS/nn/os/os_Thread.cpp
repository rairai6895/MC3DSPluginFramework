#include "os_Thread.hpp"
#include "detail/detail_Api.hpp"
#include "os_AutoStackManager.hpp"

namespace nn::os
{
    // FUN_0x129C04
    void Thread::FinalizeImpl()
    {
        if (!mIsJoined)
        {
            Result res = svc::WaitSynchronization1(mHandle, -1);

            if (res < 0)
                CTR::detail::HandleInternalError(res);

            mIsJoined = true;
        }
    }

    // FUN_0x123490
    Result Thread::TryInitializeAndStartImpl(const TypeInfo &typeInfo, void (*f)(u32), const void *param, u32 stackBottom, s32 priority, s32 coreNo, bool isAutoStack)
    {
        void *paramCopy = (void *)(stackBottom - typeInfo.size & 0xFFFFFFF8);
        if (isAutoStack == 0)
        {
            stackBottom = 0;
        }
        typeInfo.copy(param, paramCopy);
        StartParam *start = reinterpret_cast<StartParam *>(reinterpret_cast<u32>(paramCopy) - sizeof(StartParam));
        start->destroy    = typeInfo.destroy;
        start->invoke     = typeInfo.invoke;
        start->autoStack  = reinterpret_cast<u32 *>(stackBottom);
        start->param      = paramCopy;
        start->f          = f;

        Handle handle;
        Result res = svc::CreateThread(&handle, nullptr, reinterpret_cast<u32>(start), reinterpret_cast<u32>(start), detail::ConvertLibraryToSvcPriority(priority), coreNo);

        if (-1 < res)
        {
            mHandle         = handle;
            mIsJoined       = false;
            mUsingAutoStack = false;
            res             = Result();
        }

        return res;
    }

    // FUN_0x129C3C
    Result Thread::TryInitializeAndStartImplUsingAutoStack(const TypeInfo &typeInfo, void (*f)(u32), const void *param, size_t stackSize, s32 priority, int coreNo)
    {
        void *stack = s_pAutoStackManager->Construct(stackSize);

        Result res = TryInitializeAndStartImpl(typeInfo, f, param, reinterpret_cast<u32>(stack), priority, coreNo, true);
        if ((res & 0x80000000) == 0)
        {
            res                   = Result();
            this->mUsingAutoStack = 1;
        }
        else
        {
            s_pAutoStackManager->Destruct(stack, true);
        }
        return res;
    }

}    // namespace nn::os