#pragma once

#include "Minecraft/src-deps/3DS/nn/fnd/detail/detail_atomic.hpp"
#include <types.h>

namespace MC3DSPluginFramework
{
    class Task
    {
    public:
        // +0x0
        virtual Task *clone() const = 0;

        // +0x4
        virtual ~Task() = default;

        // +0xC
        virtual bool operator()() = 0;

    private:
    };

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\platform\\threading\\BackgroundWorker.cpp
    class BackGroundWorker
    {
    public:
        // 未使用でよくわからない。
        class TaskHandle
        {
        public:
            TaskHandle();
            TaskHandle(const TaskHandle &rhs);

        private:
            void                                    *m0x0;
            nn::fnd::detail_atomic::AtomicImpl<u32> *m0x4;
        };

        class Entry
        {
        };

        void sync()
        {
            reinterpret_cast<void (*)(BackGroundWorker *)>(0x107D6C)(this);
        }

        TaskHandle queue(Task &task, Task &callback, int priority, int timeout)
        {
            return reinterpret_cast<TaskHandle (*)(BackGroundWorker *, Task &, Task &, int, int)>(0x011A31C)(this, task, callback, priority, timeout);
        }

    private:
        u32 mAsync;
    };
}    // namespace MC3DSPluginFramework