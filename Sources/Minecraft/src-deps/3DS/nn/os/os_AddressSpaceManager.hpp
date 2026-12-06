#pragma once

#include "os_CriticalSection.hpp"
#include "os_MemoryBlockBase.hpp"

namespace nn::os
{
    class AddressSpaceManager
    {
    public:
        u32  Allocate(MemoryBlockBase *block, size_t size, size_t margin);
        void Free(MemoryBlockBase *block);
        void Switch(MemoryBlockBase *to, MemoryBlockBase *from);

    private:
        void            *mBegin;
        void            *mEnd;
        MemoryBlockBase *mHead;
        CriticalSection  mLock;
    };
}    // namespace nn::os