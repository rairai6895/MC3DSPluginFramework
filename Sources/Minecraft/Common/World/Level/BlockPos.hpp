#pragma once

#include "BlockFace.hpp"
#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    template <typename T>
    class Vec3;

    class BlockPos
    {
    public:
        int x, y, z;

    public:
        static inline BlockPos &MAX = *(BlockPos *)0xB0FDDC;

        constexpr void _init(int x, int y, int z)
        {
            this->x = x;
            this->y = y;
            this->z = z;
        }

        constexpr BlockPos()
        {
            _init(0, 0, 0);
        }

        constexpr BlockPos(int x, int y, int z)
        {
            _init(x, y, z);
        }

        // FUN_0x64AAB8
        BlockPos(float x, float y, float z)
        {
            _init(gstd::truncf(x), gstd::truncf(y), gstd::truncf(z));
        }

        BlockPos(const Vec3<float> &pos);

        const int &operator[](int index) const
        {
            if (index == 0)
                return x;

            if (index == 1)
                return y;

            if (index == 2)
                return z;

            ASSERT_FALSE("Invalid index for BlockPos, valid is [0,2]");
            return x;
        }

        int &operator[](int index)
        {
            if (index == 0)
                return x;

            if (index == 1)
                return y;

            if (index == 2)
                return z;

            ASSERT_FALSE("Invalid index for BlockPos, valid is [0,2]");
            return x;
        }

        bool operator==(const BlockPos &rhs) const
        {
            return x == rhs.x && y == rhs.y && z == rhs.z;
        }

        BlockPos operator+(const BlockPos &rhs) const
        {
            return { x + rhs.x, y + rhs.y, z + rhs.z };
        }

        BlockPos operator+(int v) const
        {
            return { x + v, y + v, z + v };
        }

        BlockPos operator-(const BlockPos &rhs) const
        {
            return { x - rhs.x, y - rhs.y, z - rhs.z };
        }

        BlockPos operator-(int v) const
        {
            return { x - v, y - v, z - v };
        }

        BlockPos    neighbor(BlockFace face) const;
        Vec3<float> center() const;
    };
}    // namespace MC3DSPluginFramework