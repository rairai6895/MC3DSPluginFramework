#include "BlockPos.hpp"
#include "../Phys/HitResult.hpp"
#include "../Phys/Vec3.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x64A984
    BlockPos::BlockPos(const Vec3<float> &pos)
    {
        _init(gstd::truncf(pos.x), gstd::truncf(pos.y), gstd::truncf(pos.z));
    }

    // FUN_0x731A80
    BlockPos BlockPos::neighbor(BlockFace face) const
    {
        BlockPos &offset = reinterpret_cast<BlockPos *>(0xB0B950)[face];
        return *this + offset;
    }

    // FUN_0x731A58
    Vec3<float> BlockPos::center() const
    {
        return Vec3<float>(x + 0.5f, y + 0.5f, z + 0.5f);
    }
}    // namespace MC3DSPluginFramework