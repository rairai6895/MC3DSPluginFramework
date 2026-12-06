#pragma once

#include "Minecraft/Common/Util/PoolAllocator.hpp"

namespace MC3DSPluginFramework::Util
{
    // 使い道不明
    // コンストラクタ不明
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\util/Boxed.h"
    template <typename T>
    class Boxed
    {
    public:
        void *operator new(size_t size)
        {
            ASSERT_MAIN_THREAD;
            ASSERT(size == mAllocator.BLOCK_SIZE, "Wrong allocation size!");
            return mAllocator.alloc();
        }

        void operator delete(void *mem)
        {
            mAllocator.free(mem);
        }

        T *operator->()
        {
            ASSERT(mPtr, "Cannot dereference an empty pointer");
            return mPtr;
        }

        T &operator*()
        {
            ASSERT(mPtr, "Cannot dereference an empty pointer");
            return *mPtr;
        }

    private:
        static PoolAllocator mAllocator;

        T *mPtr;
    };
}    // namespace MC3DSPluginFramework::Util