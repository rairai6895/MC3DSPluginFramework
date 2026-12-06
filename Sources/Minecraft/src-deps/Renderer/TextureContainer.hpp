#pragma once

#include "ImageDescription.hpp"
#include "Minecraft/src-deps/Core/Resource/ImageBuffer.hpp"

namespace MC3DSPluginFramework
{
    // TextureData?
    class TextureContainer
    {
    public:
        TextureContainer();

        // FUN_0x4FC0B8
        ImageBuffer &getImageBuffer(size_t i)
        {
            return m0x40[i];
        }

        // FUN_0x715CE4
        bool isValid() const
        {
            return !m0x40.empty() && mImageDescription.mTextureFormat != 0;
        }

        gstd::vector<ImageBuffer> m0x40;
        gstd::string              m0x4C;
        ImageDescription          mImageDescription;    // +0x50
        ResourceLocation          mResourceLocation;    // +0x84
    };
}    // namespace MC3DSPluginFramework