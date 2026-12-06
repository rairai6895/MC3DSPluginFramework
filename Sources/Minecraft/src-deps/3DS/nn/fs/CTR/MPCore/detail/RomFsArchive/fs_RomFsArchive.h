#pragma once

#include "../fs_IFile.hpp"

namespace nn::fs::CTR::MPCore::detail::RomFsArchive
{
    class File : public IFile
    {
    public:
        // FUN_0x4ABF94
        // +0x0
        Result TryRead(s32 *readSize, s64 offset, void *buffer, size_t size) override;

    private:
        // 0x9D8F80
    };
}    // namespace nn::fs::CTR::MPCore::detail::RomFsArchive