#pragma once

#include "types.h"

namespace nn
{
    class Handle
    {
    public:
        Handle() :
            mHandle(0) {}

        explicit Handle(u32 handle) :
            mHandle(handle) {}

        bool isValid() const
        {
            return mHandle != 0;
        }

        u32 GetPrintableBits() const
        {
            return mHandle;
        }

        bool operator==(const Handle &rhs) const { return mHandle == rhs.mHandle; }
        bool operator!=(const Handle &rhs) const { return mHandle != rhs.mHandle; }

    private:
        u32 mHandle;
    };

    static inline Handle &CUR_PROCESS = *(Handle *)0x98E250;
}    // namespace nn