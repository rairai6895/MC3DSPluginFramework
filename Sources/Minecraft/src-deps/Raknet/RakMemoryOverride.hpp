#pragma once

#include "Minecraft/gstd/gstd_alloc.hpp"

namespace MC3DSPluginFramework::RakNet
{
    inline void *_RakMalloc(size_t size, const char *file, unsigned int line)
    {
        return gstd::malloc(size);
    }

    // FUN_0x6099A0
    inline void _RakFree(void *p, const char *file, unsigned int line)
    {
        gstd::free(p);
    }

    // FUN_0x14BC50
    inline void DefaultOutOfMemoryHandler(const char *file, size_t line)
    {
    }

    inline void *(*rakMalloc)(size_t size, const char *file, unsigned int line) = _RakMalloc;    // 0xA366E0
    inline void (*rakFree)(void *p, const char *file, unsigned int line)        = _RakFree;    // 0xA366E8
    inline void (*notifyOutOfMemory)(const char *file, unsigned int line)       = DefaultOutOfMemoryHandler;    // 0xA366EC

}    // namespace MC3DSPluginFramework::RakNet