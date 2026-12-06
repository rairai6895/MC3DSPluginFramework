#pragma once

#include "ImageDescription.hpp"

namespace MC3DSPluginFramework
{
    // 仮名
    class Texture
    {
    public:
        // FUN_0x4F05B8
        Texture() :
            mTexId(0),
            mFormat(0)
        {
        }

        TextureDescription mTextureDescription;    // +0x0
        int                mTexId;    // +0x38
        int                mFormat;    // +0x3C
    };
}    // namespace MC3DSPluginFramework