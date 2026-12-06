#pragma once

#include "../svc/svc_Api.hpp"
#include "os_HandleObject.hpp"

namespace nn::os
{
    class AutoStackManager;

    class Thread : public HandleObject
    {
    public:
        struct StartParam
        {
            void (*destroy)(void *param);    // +0x0
            void (*invoke)(void (*f)(u32), const void *param);    // +0x4
            void (*f)(u32);    // +0x8
            void *param;    // +0xC
            u32  *autoStack;    // +0x10
        };

        struct TypeInfo
        {
            size_t size;
            void (*copy)(const void *src, void *dst);
            void (*destroy)(void *param);
            void (*invoke)(void (*f)(u32), const void *param);
        };

        Thread() :
            mIsJoined(true)
        {
        }

        void FinalizeImpl();

        ~Thread()
        {
            FinalizeImpl();
        }

        Result TryInitializeAndStartImpl(const TypeInfo &typeInfo, void (*f)(u32), const void *param, u32 stackBottom, s32 priority, s32 coreNo, bool isAutoStack);
        Result TryInitializeAndStartImplUsingAutoStack(const TypeInfo &typeInfo, void (*f)(u32), const void *param, size_t stackSize, s32 priority, int coreNo);

    private:
        static inline AutoStackManager *s_pAutoStackManager = *(AutoStackManager **)0xA35758;

    private:
        bool mIsJoined;    // +0x4
        bool mUsingAutoStack;    // +0x8
    };

}    // namespace nn::os