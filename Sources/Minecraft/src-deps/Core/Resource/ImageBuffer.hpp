#pragma once

#include "../../Renderer/BaseImageDescription.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\Core\\Resource\\ImageBuffer.cpp"
    class ImageBuffer
    {
    public:
        // FUN_0x4F0DC4
        ~ImageBuffer();

        int                  m0x0;
        int                  mSubimageSize;    // +0x4
        int                  mArrayCount;    // +0x8
        BaseImageDescription mBaseImageDescription;    // +0xC
    };
}    // namespace MC3DSPluginFramework