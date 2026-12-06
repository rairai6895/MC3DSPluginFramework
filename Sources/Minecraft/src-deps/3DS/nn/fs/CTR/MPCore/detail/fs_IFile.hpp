#pragma once

#include <types.h>

namespace nn::fs::CTR::MPCore::detail
{
    class IFile
    {
    public:
        // +0x0
        virtual Result TryRead(s32 *readSize, s64 offset, void *buffer, size_t size) = 0;

        // +0x4
        virtual Result TryWrite(s32 *writtenSize, s64 offset, const void *buffer, size_t size, bool flush) = 0;

        virtual void vFunc0x8() = delete;

        // +0xC
        virtual Result TryGetSize(s64 *size) const = 0;

        virtual void vFunc0x10() = delete;

        // +0x14
        virtual Result TryFlush() = 0;

        // +0x18
        virtual Result TrySetPriority(s32 priority) = 0;

        virtual void vFunc0x1C() = delete;
        virtual void vFunc0x20() = delete;

        // +0x24
        virtual Result OpenLinkHandle(nn::Handle *handle) = 0;

        virtual void vFunc0x28() = delete;
        virtual void vFunc0x2C() = delete;

        // +0x30
        virtual void Close() = 0;

        // +0x34
        virtual ~IFile() = default;

    private:
    };
}    // namespace nn::fs::CTR::MPCore::detail