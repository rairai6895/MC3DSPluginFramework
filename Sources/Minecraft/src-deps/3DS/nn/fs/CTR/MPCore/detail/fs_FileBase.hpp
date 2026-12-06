#pragma once

#include "fs_UserFileSystem.hpp"

namespace nn::fs::CTR::MPCore::detail
{
    class IFile;

    class FileBase
    {
    public:
        // FUN_0x115384
        // _ZNK2nn2fs6detail8FileBase10TryGetSizeEPx
        Result TryGetSize(s64 *size)
        {
            s64    out;
            Result res = UserFileSystem::TryGetFileSize(&out);

            if (res < 0)
            {
                mSize = 0;
            }
            else
            {
                mSize = out;
                *size = out;
            }

            return res;
        }

        IFile *mIFile;    // +0x0
        s64    m0x4;    // +0x4
        s64    mSize;    // +0xC
    };
}    // namespace nn::fs::CTR::MPCore::detail