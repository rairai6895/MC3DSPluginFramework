#pragma once

#include "BlockPos.hpp"

namespace MC3DSPluginFramework
{
    class ChunkPos
    {
    public:
        int x, y;

    public:
        // FUN_0x64CA6C
        constexpr explicit ChunkPos(const BlockPos &pos)
        {
            this->x = pos.x >> 4;
            this->y = pos.z >> 4;
        }

        constexpr bool operator==(const ChunkPos &rhs) const
        {
            return this->x == rhs.x && this->y == rhs.y;
        }

        constexpr bool operator<(const ChunkPos &rhs) const
        {
            if (this->y == rhs.y)
                return this->x < rhs.x;
            return this->y < rhs.y;
        }
    };
}    // namespace MC3DSPluginFramework