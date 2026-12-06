#pragma once

#include "BlockPos.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\world/level/ChunkBlockPos.h"
    class ChunkBlockPos
    {
    public:
        u8  x, z;
        u16 y;

    public:
        // FUN_0x206DD8
        constexpr explicit ChunkBlockPos(const BlockPos &pos) :
            x(pos.x & 0xF),
            z(pos.z & 0xF),
            y(pos.y)
        {
        }

        bool isInChunk2D() const
        {
            return (x < 16) && (z < 16);
        }

        // FUN_0x6BCD7C
        u8 index2D() const
        {
            ASSERT(isInChunk2D(), "Using invalid Chunk tile pos");
            return x + z * 16;
        }

        constexpr bool operator<(const ChunkBlockPos &rhs) const
        {
            return ((int)this->x | (int)this->y << 16 | (int)this->z << 8) < ((int)rhs.x | (int)rhs.y << 16 | (int)rhs.z << 8);
        };

        constexpr BlockPos operator+(const BlockPos &rhs) const
        {
            return BlockPos(rhs.x + x, rhs.y + y, rhs.z + z);
        }
    };
}    // namespace MC3DSPluginFramework
