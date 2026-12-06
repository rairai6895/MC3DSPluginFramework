#pragma once

#include <cstring>
#include <string>

namespace MC3DSPluginFramework::gstd
{
    inline int memcmp(const void *mem1, const void *mem2, size_t size)
    {
        return reinterpret_cast<int (*)(const void *, const void *, size_t)>(0x101B44 | 1)(mem1, mem2, size);
    }

    // FUN_0x2FEBA8 thumb
    inline void *memcpy(void *dest, const void *src, size_t size)
    {
        // 0x12CE5C
        return reinterpret_cast<void *(*)(void *, const void *, size_t)>(0x3001D0)(dest, src, size);
    }

    inline size_t strlen(const char *str)
    {
        return reinterpret_cast<size_t (*)(const char *)>(0x2FE990)(str);
    }

    inline size_t wcslen(const wchar_t *str)
    {
        return reinterpret_cast<size_t (*)(const wchar_t *)>(0x10156E | 1)(str);
    }

    inline void *memchr(const void *s, int c, size_t n)
    {
        return reinterpret_cast<void *(*)(const void *, int, size_t)>(0x101580 | 1)(s, c, n);
    }

    inline char tolower(int c)
    {
        return reinterpret_cast<char (*)(int)>(0x2FFD90 | 1)(c);
    }

    // FUN_0x103220
    inline size_t strcspn(const char *str, const char *reject)
    {
        const char *p1 = str;

        for (; *p1 != '\0'; ++p1)
            for (const char *p2 = reject; *p2 != '\0'; ++p2)
                if (*p1 == *p2)
                    return p1 - str;

        return p1 - str;
    }

    inline int strncasecmp(const char *str1, const char *str2, size_t size)
    {
        return reinterpret_cast<int (*)(const char *, const char *, size_t)>(0x100EEA)(str1, str2, size);
    }
}    // namespace MC3DSPluginFramework::gstd