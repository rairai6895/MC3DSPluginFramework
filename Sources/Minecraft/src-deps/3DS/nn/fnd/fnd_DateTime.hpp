#pragma once

#include <types.h>

namespace nn::fnd
{
    class DateTime
    {
    public:
        DateTime() :
            mMilliSeconds(0)
        {
        }

        DateTime(const DateTime &rhs) :
            mMilliSeconds(rhs.mMilliSeconds)
        {
        }

        static DateTime GetNow()
        {
            return reinterpret_cast<DateTime (*)()>(0x123CEC)();
        }

        static DateTime FromParameters(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 milliSecond)
        {
            return reinterpret_cast<DateTime (*)(s32, s32, s32, s32, s32, s32, s32)>(0x129F70)(year, month, day, hour, minute, second, milliSecond);
        }

    private:
        s64 mMilliSeconds;
    };
}    // namespace nn::fnd