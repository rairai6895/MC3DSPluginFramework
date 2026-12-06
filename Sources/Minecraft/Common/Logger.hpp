#pragma once

#include "Thread.hpp"

#define LOGGER_ON

#ifdef LOGGER_ON

#define LOG(condition, msg) \
    reinterpret_cast<void (*)(const char *, const char *, int, int, const char *, const char *)>(0x144474)(msg, #condition, 0, __LINE__, __FILE__, __func__)

#define LOG_V(unk1, level, fmt, args...) \
    reinterpret_cast<void (*)(int, LogLevel, const char *, int, const char *, ...)>(0x114F50)(unk1, level, __func__, __LINE__, fmt, ##args)

#define ASSERT(condition, msg) \
    if (!(condition))          \
    LOG(#condition, msg)

#define ASSERT_FALSE(msg) \
    ASSERT(false, msg)

#define ASSERT_MAIN_THREAD \
    ASSERT(gstd::this_thread::get_id() == gMainThread, "This code should only be executed on the main thread")

#else
#define LOG(condition, msg)
#define LOG_V(unk1, level, fmt, args...)

#define ASSERT(condition, msg)
#define ASSERT_FALSE(msg)
#define ASSERT_MAIN_THREAD
#endif

namespace MC3DSPluginFramework
{
    enum class LogLevel {
        Notice  = 1 << 0,
        Info    = 1 << 1,
        Warning = 1 << 2,
        Error   = 1 << 3,
    };
}    // namespace MC3DSPluginFramework
