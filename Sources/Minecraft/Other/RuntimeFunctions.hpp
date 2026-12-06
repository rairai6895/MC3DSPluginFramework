#pragma once

#include "Minecraft/gctr/gsvc.hpp"
#include <cstddef>

namespace MC3DSPluginFramework::Runtime
{
    // FUN_0x1003BC
    inline void *__construct_array(void *ptr, void (*constructor)(void *), int size, int count)
    {
        if (constructor)
            for (int i = 0; i < count; ++i)
                constructor(reinterpret_cast<void *>(reinterpret_cast<int>(ptr) + i * size));

        return ptr;
    }

    inline void __aeabi_memclr(void *dest, size_t n)
    {
        reinterpret_cast<void (*)(void *, size_t)>(0x121678)(dest, n);
    }

    // FUN_0x125160
    inline void __terminate()
    {
        using fp = void (*)(int, int, int, int, int);

        fp handler = *(fp *)0xA356DC;

        if (handler)
        {
            *(fp *)0xA356DC = nullptr;
            handler(0, 0, 0, 0, 0);
        }

        gsvc::Break(UserBreakType::USERBREAK_PANIC);
    }
}    // namespace MC3DSPluginFramework::Runtime