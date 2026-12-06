#pragma once

#include "../../Handle.hpp"

namespace nn::fs::ipc
{
    class File
    {
    public:
        explicit File(nn::Handle session) :
            mSession(session) {}

        Result Read(s32 *readSize, s64 offset, void *buffer, size_t size)
        {
            return reinterpret_cast<Result (*)(File *, s32 *, s64, const void *, size_t)>(0x4AD5B0)(this, readSize, offset, buffer, size);
        }

        Result Write(s32 *writtenSize, s64 offset, const void *buffer, size_t size, bool flush)
        {
            return reinterpret_cast<Result (*)(File *, s32 *, s64, const void *, size_t, bool)>(0x4AD634)(this, writtenSize, offset, buffer, size, flush);
        }

        Result GetSize(s64 *size)
        {
            return reinterpret_cast<Result (*)(File *)>(0x4AD694)(this);
        }

        Result SetPriority(s32 priority)
        {
            return reinterpret_cast<Result (*)(File *, s32)>(0x4AD548)(this, priority);
        }

        Result OpenLinkFile(nn::Handle *file)
        {
            return reinterpret_cast<Result (*)(File *, nn::Handle *)>(0x4AD578)(this, file);
        }

    private:
        nn::Handle mSession;
    };
}    // namespace nn::fs::ipc