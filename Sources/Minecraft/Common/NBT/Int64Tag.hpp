#pragma once

#include "Minecraft/Common/NBT/Tag.hpp"

namespace MC3DSPluginFramework
{
    class Int64Tag : public Tag
    {
        USE_GAME_ALLOCATOR
    public:
        Int64Tag(s64 value) :
            mValue(value)
        {
            *(u32 *)this = 0x9D0BF8;
        }

        s64 mValue;
    };
}    // namespace MC3DSPluginFramework