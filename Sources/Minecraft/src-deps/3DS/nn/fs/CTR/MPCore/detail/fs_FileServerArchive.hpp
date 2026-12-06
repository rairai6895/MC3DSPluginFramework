#pragma once

#include "../../../../os/os_HandleObject.hpp"
#include "../../../ipc/ipc_File.hpp"
#include "../../../ipc/ipc_FileSystem.hpp"
#include "fs_IArchive.hpp"
#include "fs_IFile.hpp"

namespace nn::fs::CTR::MPCore::detail
{
    class FileServerArchive : public IArchive, public os::HandleObject
    {
    public:
        class File : public IFile, public os::HandleObject
        {
        public:
            Result TryRead(s32 *readSize, s64 offset, void *buffer, size_t size) override;
            Result TryWrite(s32 *writtenSize, s64 offset, const void *buffer, size_t size, bool flush) override;
            Result TryGetSize(s64 *size) const override;
            Result TryFlush() override;
            Result TrySetPriority(s32 priority) override;
            Result OpenLinkHandle(nn::Handle *handle) override;
            void   Close() override;

            // FUN_0x4ACE00
            // +0x34
            ~File() override = default;

        private:
            ipc::File GetIpcFile() const;

        private:
            // 0x9D9034
        };

    public:
        // FUN_0x4ACE28
        // +0x0
        Result OpenFile(IFile **file, const fslow::LowPath &path, u32 mode) override;

        // FUN_0x4ACA94
        // +0x4
        // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchive13OpenDirectoryEPPNS3_10IDirectoryERKNS_5fslow7LowPathIPKcPKwEE
        Result OpenDirectory(IDirectory **directory, const fslow::LowPath &path) override;

        // FUN_0x4AC984
        // +0x8
        // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchive10DeleteFileERKNS_5fslow7LowPathIPKcPKwEE
        Result DeleteFile(const fslow::LowPath &path) override;

        // FUN_0x4AC9E0
        // +0xC
        Result RenameFile(const fslow::LowPath &path, const fslow::LowPath &newPath) override;

        // FUN_0x4ACB9C
        // +0x10
        Result DeleteDirectory(const fslow::LowPath &path) override;

        // FUN_0x4AC914
        // +0x18
        // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchive10CreateFileERKNS_5fslow7LowPathIPKcPKwEEx
        Result CreateFile(const fslow::LowPath &path, s64 size) override;

        // FUN_0x4ACB40
        // +0x1C
        // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchive15CreateDirectoryERKNS_5fslow7LowPathIPKcPKwEE
        Result CreateDirectory(const fslow::LowPath &path) override;

        // FUN_0x4ACA44
        // +0x30
        void DeleteObject() override;

        // FUN_0x4ACFC4
        // +0x34
        // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchiveD1Ev
        ~FileServerArchive() override;

    private:
        ipc::FileSystem GetIpcFileSystem() const;

    private:
        // 0x9D9098
    };
}    // namespace nn::fs::CTR::MPCore::detail