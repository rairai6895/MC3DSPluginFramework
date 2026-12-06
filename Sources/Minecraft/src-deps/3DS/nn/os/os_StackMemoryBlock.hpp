#pragma once

#include "os_MemoryBlockBase.hpp"

namespace nn::os
{
    class StackMemoryBlock : public MemoryBlockBase
    {
    };

    namespace detail
    {
        NAKED void CallOnStack(u32 stackTop, void (*f)(StackMemoryBlock *), StackMemoryBlock *arg, u32 returnAddress);
    }

}    // namespace nn::os

extern "C" {
void nnosStackMemoryBlockFree(nn::os::StackMemoryBlock *block);
void nnosStackMemoryBlockInitialize(nn::os::StackMemoryBlock *block);
u32  nnosStackMemoryBlockGetStackBottom(nn::os::StackMemoryBlock *block);
void nnosStackMemoryBlockAllocate(nn::os::MemoryBlockBase *block, int size);
}