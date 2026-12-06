#pragma once

#include <types.h>

namespace nn::os
{
    class MemoryBlockBase
    {
    public:
        u32 GetAddress() const
        {
            return mAddress;
        }

        MemoryBlockBase *mNext;    // +0x0
        MemoryBlockBase *mPrev;    // +0x4
        u32              mAddress;    // +0x8
        int              mSize;    // +0xC
        bool             mIsReadOnly;    // +0x10
    };
}    // namespace nn::os