#include "fs_FileServerArchive.hpp"
#include "../../../../err/CTR/CTR_Api.h"

namespace nn::fs::CTR::MPCore::detail
{
    // FUN_0x4ACCA8
    // +0x0
    Result FileServerArchive::File::TryRead(s32 *readSize, s64 offset, void *buffer, size_t size)
    {
        return GetIpcFile().Read(readSize, offset, buffer, size);
    }

    // FUN_0x4ACD70
    // +0x4
    // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchive4File8TryWriteEPixPKvjb
    Result FileServerArchive::File::TryWrite(s32 *writtenSize, s64 offset, const void *buffer, size_t size, bool flush)
    {
        return GetIpcFile().Write(writtenSize, offset, buffer, size, flush);
    }

    // FUN_0x712604
    // +0xC
    Result FileServerArchive::File::TryGetSize(s64 *size) const
    {
        return GetIpcFile().GetSize(size);
    }

    // FUN_0x4ACCE8
    // +0x14
    Result FileServerArchive::File::TryFlush()
    {
        s32 writtenSize;
        return GetIpcFile().Write(&writtenSize, 0, &writtenSize, 0, true);
    }

    // FUN_0x4ACC18
    // +0x18
    Result FileServerArchive::File::TrySetPriority(s32 priority)
    {
        return GetIpcFile().SetPriority(priority);
    }

    // FUN_0x4ACBF8
    // +0x24
    Result FileServerArchive::File::OpenLinkHandle(nn::Handle *handle)
    {
        return GetIpcFile().OpenLinkFile(handle);
    }

    // FUN_0x4ACC38
    // +0x30
    // _ZN2nn2fs3CTR6MPCore6detail17FileServerArchive4File5CloseEv
    void FileServerArchive::File::Close()
    {
        reinterpret_cast<void (*)(FileServerArchive::File *)>(0x4ACC38)(this);
    }

    // FUN_0x712624
    ipc::File FileServerArchive::File::GetIpcFile() const
    {
        if (!GetHandle().isValid())
            nn::err::CTR::ThrowFatalErrAll(0xE0A046DA, nn::err::CTR::GetCurrentAddress());

        return nn::fs::ipc::File(GetHandle());
    }

    // FUN_0x7125DC
    ipc::FileSystem FileServerArchive::GetIpcFileSystem() const
    {
        if (!GetHandle().isValid())
            nn::err::CTR::ThrowFatalErrAll(0xE0A046DA, nn::err::CTR::GetCurrentAddress());

        return nn::fs::ipc::FileSystem(GetHandle());
    }
}    // namespace nn::fs::CTR::MPCore::detail