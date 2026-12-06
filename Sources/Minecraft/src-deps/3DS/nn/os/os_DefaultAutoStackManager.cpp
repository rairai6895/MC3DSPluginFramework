#include "os_DefaultAutoStackManager.hpp"
#include "os_StackMemoryBlock.hpp"

namespace nn::os
{
    // 0x4BA50C
    DefaultAutoStackManager::~DefaultAutoStackManager()
    {
        if (mIsMutexInitialized)
        {
            mMutex.Finalize();
            mIsMutexInitialized = false;
        }
    }

    // FUN_0x4BA468
    void *DefaultAutoStackManager::Construct(size_t stackSize)
    {
        if (!mIsMutexInitialized)
        {
            mMutex.Initialize(false);
            mIsMutexInitialized = true;
        }

        StackMemoryBlock block;
        nnosStackMemoryBlockAllocate(&block, stackSize);
        u32               bottom  = nnosStackMemoryBlockGetStackBottom(&block);
        StackMemoryBlock *inStack = reinterpret_cast<StackMemoryBlock *>(bottom - 0x18);
        nnosStackMemoryBlockInitialize(inStack);
        detail::Switch(inStack, &block);
    }

    // FUN_0x4BA410
    void DefaultAutoStackManager::Destruct(void *stackBottom, bool isError)
    {
        StackMemoryBlock *block = reinterpret_cast<StackMemoryBlock *>(stackBottom);

        if (isError)
        {
            nnosStackMemoryBlockFree(block);
            return;
        }

        mMutex.Lock();

        detail::CallOnStack(reinterpret_cast<u32>(this + 1), nnosStackMemoryBlockFree, block, reinterpret_cast<u32>(__builtin_return_address(0)));
    }
}    // namespace nn::os