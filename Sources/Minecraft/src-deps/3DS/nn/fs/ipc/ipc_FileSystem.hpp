#pragma once

#include "../../Handle.hpp"

namespace nn::fs::ipc
{
    class FileSystem
    {
    public:
        explicit FileSystem(nn::Handle session) :
            mSession(session) {}

        // FUN_0x4AD694
        Result GetSize(s64 *size);

        // FUN_0x4AD608
        Result Close();

    private:
        nn::Handle mSession;
    };
}    // namespace nn::fs::ipc
