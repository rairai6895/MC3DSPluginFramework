#pragma once

#include <stddef.h>

namespace MC3DSPluginFramework
{
    // 仮名
    class BaseImageDescription
    {
    public:
        // 0x4FA760
        BaseImageDescription(int w, int h, char format, int size, bool cubeMap) :
            mWidth(w),
            mHeight(h),
            mTextureFormat(format),
            mArraySizeOrDepth(size),
            mIsCubeMap(cubeMap)
        {
        }

        // FUN_0x71593C
        // 仮名
        virtual size_t getStorageSize() const
        {
            return (mIsCubeMap ? 6 : mArraySizeOrDepth) * getSubimageSize();
        }

        // inline
        static int getStrideFromFormat(int format)
        {
            return reinterpret_cast<int (*)(int)>(0x4FA650)(format);
        }

        // FUN_0x715A60
        // 仮名
        size_t getSubimageSize() const
        {
            if (mWidth && mHeight)
                return mWidth * mHeight * getStrideFromFormat(mTextureFormat);
            return 0;
        }

        // FUN_0x715928
        size_t getArraySize() const
        {
            return mIsCubeMap ? 6 : mArraySizeOrDepth;
        }

        // FUN_0x715E98
        int getMipWidth(size_t mipCount)
        {
            return mWidth >> (mipCount & 0xFF);
        }

        // FUN_0x715EA4
        int getMipHeight(size_t mipCount)
        {
            return mHeight >> (mipCount & 0xFF);
        }

        // 0x9D9410

        int    mWidth;    // +0x4
        int    mHeight;    // +0x8
        char   mTextureFormat;    // +0xC
        size_t mArraySizeOrDepth;    // +0x10
        bool   mIsCubeMap;    // +0x14
    };
}    // namespace MC3DSPluginFramework