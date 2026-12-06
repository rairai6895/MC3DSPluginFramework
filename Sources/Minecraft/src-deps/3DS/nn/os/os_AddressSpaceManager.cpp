#include "os_AddressSpaceManager.hpp"

namespace nn::os
{
    // FUN_0x11B63C
    u32 AddressSpaceManager::Allocate(MemoryBlockBase *block, size_t size, size_t margin)
    {
        reinterpret_cast<u32 (*)(AddressSpaceManager *, MemoryBlockBase *, size_t, size_t)>(0x11B63C)(this, block, size, margin);
    }

    // FUN_0x0x123390
    void AddressSpaceManager::Free(MemoryBlockBase *block)
    {
        mLock.Lock();

        if (block->mNext == block)
        {
            this->mHead = nullptr;
        }
        else
        {
            if (this->mHead == block)
                this->mHead = this->mHead->mPrev;

            block->mPrev->mNext = block->mNext;
            block->mNext->mPrev = block->mPrev;
        }
        block->mPrev    = nullptr;
        block->mNext    = nullptr;
        block->mAddress = 0;
        block->mSize    = 0;

        mLock.Unlock();
    }

    // FUN_0x4BA210
    void AddressSpaceManager::Switch(MemoryBlockBase *to, MemoryBlockBase *from)
    {
        mLock.Lock();

        size_t size  = from->mSize;
        to->mAddress = from->mAddress;
        to->mSize    = size;

        if (this->mHead == from)
        {
            if (!this->mHead)
            {
                to->mPrev = to;
                to->mNext = to;
            }
            else
            {
                to->mPrev                 = this->mHead;
                this->mHead->mNext->mPrev = to;
                to->mNext                 = this->mHead->mNext;
                this->mHead->mNext        = to;
            }
            this->mHead = to;
        }
        else if (!from)
        {
            if (!this->mHead)
            {
                to->mPrev   = to;
                to->mNext   = to;
                this->mHead = to;
            }
            else
            {
                to->mPrev                 = this->mHead;
                this->mHead->mNext->mPrev = to;
                to->mNext                 = this->mHead->mNext;
                this->mHead->mNext        = to;
            }
        }
        else
        {
            to->mPrev          = from;
            from->mNext->mPrev = to;
            to->mNext          = from->mNext;
            from->mNext        = to;
        }
        from->mAddress = 0;
        from->mSize    = 0;
        if (from->mNext == from)
        {
            this->mHead = nullptr;
        }
        else
        {
            if (this->mHead == from)
            {
                this->mHead = this->mHead->mPrev;
            }
            from->mPrev->mNext = from->mNext;
            from->mNext->mPrev = from->mPrev;
        }

        from->mPrev = nullptr;
        from->mNext = nullptr;

        mLock.Unlock();
    }
}    // namespace nn::os