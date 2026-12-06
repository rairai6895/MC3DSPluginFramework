#pragma once

#include "../Chunk/ChunkViewSource.hpp"
#include "Minecraft/gstd/gstd_unique_ptr.hpp"

namespace MC3DSPluginFramework
{
    class MapItemTrackedEntity
    {
        int                               m0x0;
        int                               m0x4;
        int                               m0x8;
        int                               m0xC;
        int                               m0x10;
        int                               m0x14;
        int                               m0x18;
        int                               m0x1C;
        int                               m0x20;
        int                               m0x24;
        int                               m0x28;
        int                               m0x2C;
        int                               m0x30;
        int                               m0x34;
        int                               m0x38;
        int                               m0x3C;
        int                               m0x40;
        int                               m0x44;
        gstd::unique_ptr<ChunkViewSource> m0x48;
        int                               m0x4C;
    };
}    // namespace MC3DSPluginFramework