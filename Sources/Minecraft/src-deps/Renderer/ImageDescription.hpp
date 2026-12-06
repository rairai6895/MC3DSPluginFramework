#pragma once

#include "BaseImageDescription.hpp"
#include "Minecraft/Common/CommonTypes.hpp"
#include "Minecraft/Common/Resources/ResourceLocation.hpp"
#include "Minecraft/gstd/gstd_string.hpp"
#include "Minecraft/src-deps/Core/Resource/ImageBuffer.hpp"

namespace MC3DSPluginFramework
{
    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\Core\\Renderer\\ImageDescription.cpp
    class ImageDescription : public BaseImageDescription
    {
    public:
        // バイナリに乗ってないので仮定義
        ImageDescription() :
            BaseImageDescription(0, 0, 0, 1, false),
            m0x18(0),
            m0x1C(0),
            mMipCount(1),
            m0x24(1),
            m0x28(0),
            mBindFlags(8),
            m0x30(0)
        {
        }

        // FUN_0x4FFCD4
        ImageDescription(const BaseImageDescription &base, int bindFlags) :
            BaseImageDescription(base.mWidth, base.mHeight, base.mTextureFormat, base.mArraySizeOrDepth, base.mIsCubeMap),
            m0x18(0),
            m0x1C(0),
            mMipCount(1),
            m0x24(1),
            m0x28(0),
            mBindFlags(bindFlags),
            m0x30(0)
        {
        }

        // FUN_0x715EB0
        size_t getStorageSize() const override
        {
            size_t level = BaseImageDescription::getStorageSize();
            size_t total = level;
            for (int i = 1; i < mMipCount; ++i)
            {
                level >>= 2;
                total += level;
            }
            return total;
        }

        // 0x9D94CC

        int          m0x18;
        int          m0x1C;
        int          mMipCount;    // +0x20
        int          m0x24;
        int          m0x28;
        int          mBindFlags;    // +0x2C
        char         m0x30;
        unknown_t<3> pad0x31_0x33;
    };

    // 仮名
    class TextureDescription : public ImageDescription
    {
    public:
        // 0x4F3A20
        TextureDescription() :
            mIsCreated(0),
            m0x35(1)
        {
        }

        char mIsCreated;    // +0x34
        char m0x35;
    };

}    // namespace MC3DSPluginFramework