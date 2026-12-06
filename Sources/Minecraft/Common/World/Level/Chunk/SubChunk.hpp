#pragma once

#include "../Block/BlockData.hpp"
#include "DataLayer.hpp"
#include "Minecraft/Other/RuntimeFunctions.hpp"
#include "SubChunkBrightnessStorage.hpp"

#include <array>

namespace MC3DSPluginFramework
{
    struct DirtyTicksCounter
    {
        int m0x0;
        int m0x4;

        // FUN_0x3568F4
        DirtyTicksCounter() :
            m0x0(-0x80000000), m0x4(0) {}

        // FUN_0x3568DC
        void touch()
        {
            int v = m0x0;

            if (m0x0 < 1)
                m0x0 = 0;

            m0x0 = v;
            m0x4 = v;
        }
    };

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\chunk\\SubChunk.cpp"
    class SubChunk
    {
    public:
        SubChunk(int p1, int p2);
        void *operator new(size_t);
        void  operator delete(void *);

        static constexpr size_t                     CHUNK_SIZE = 16 * 16 * 16;
        BlockID                                     mBlocks[CHUNK_SIZE];    // +0x0
        DataLayer<CHUNK_SIZE>                       mData;    // +0x1000
        gstd::unique_ptr<SubChunkBrightnessStorage> mSubChunkBrightnessStorage;    // +0x1800
        DirtyTicksCounter                           mDirtyTicksCounter;    // +0x1804
    };
}    // namespace MC3DSPluginFramework