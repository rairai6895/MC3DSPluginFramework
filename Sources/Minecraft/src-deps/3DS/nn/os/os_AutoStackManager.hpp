#pragma once

#include "detail/detail_Api.hpp"
#include "os_Mutex.hpp"
#include "os_StackMemoryBlock.hpp"

namespace nn::os
{
    class AutoStackManager
    {
    public:
        AutoStackManager()                                      = default;
        virtual ~AutoStackManager()                             = default;    // +0x0
        virtual void *Construct(size_t stackSize)               = 0;    // +0x8
        virtual void  Destruct(void *stackBottom, bool isError) = 0;    // +0xC

    private:
    };
}    // namespace nn::os