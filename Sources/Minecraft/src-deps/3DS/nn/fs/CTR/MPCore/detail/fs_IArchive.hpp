#pragma once

#include "../../../../fslow/fslow_LowPath.hpp"

namespace nn::fs::CTR::MPCore::detail
{
    class IArchive;

    struct ArchiveEntry
    {
        u32       keyLow;
        u32       keyHigh;
        IArchive *archive;
        u32       padding;
    };

    class IFile;
    class IDirectory;

    class IArchive
    {

    public:
        // +0x0
        virtual Result OpenFile(IFile **file, const fslow::LowPath &path, u32 mode);

        // +0x4
        virtual Result OpenDirectory(IDirectory **directory, const fslow::LowPath &path);

        // +0x8
        virtual Result DeleteFile(const fslow::LowPath &path);

        // +0xC
        virtual Result RenameFile(const fslow::LowPath &path, const fslow::LowPath &newPath);

        // +0x10
        virtual Result DeleteDirectory(const fslow::LowPath &path);

        virtual void vFunc0x14() = delete;

        // +0x18
        virtual Result CreateFile(const fslow::LowPath &path, s64 size);

        // +0x1C
        virtual Result CreateDirectory(const fslow::LowPath &path);

        virtual void vFunc0x20() = delete;
        virtual void vFunc0x24() = delete;
        virtual void vFunc0x28() = delete;
        virtual void vFunc0x2C() = delete;

        // +0x30
        virtual void DeleteObject();

        // +0x34
        virtual ~IArchive();

    private:
    };

    // FUN_0x1335FC
    // _ZN2nn2fs3CTR6MPCore6detail11FindArchiveIwEEPNS3_8IArchiveEPKT_
    IArchive *FindArchive(const wchar_t *path)
    {
        if (!path)
            return nullptr;

        u32 keyLow  = 0;
        u32 keyHigh = 0;
        int index   = 0;

        while (index < 8)
        {
            wchar_t c = path[index];
            if (c == L':')
            {
                break;
            }
            if (c == L'\0')
            {
                keyLow  = 0;
                keyHigh = 0;
                break;
            }

            u32 prevHigh = keyLow >> 24;
            u32 charVal  = static_cast<u32>(static_cast<char>(c));

            keyLow  = charVal | (keyLow << 8);
            keyHigh = prevHigh | (keyHigh << 8) + (static_cast<s32>(charVal) >> 31);

            index++;
        }

        if (keyLow == 0 && keyHigh == 0)
        {
            return nullptr;
        }

        ArchiveEntry *table = reinterpret_cast<ArchiveEntry *>(0xB2A400);

        for (int i = 0; i < 32; i += 2)
        {
            if (table[i].keyLow == keyLow && table[i].keyHigh == keyHigh)
                return table[i].archive;

            if (table[i + 1].keyLow == keyLow && table[i + 1].keyHigh == keyHigh)
                return table[i + 1].archive;
        }

        return nullptr;
    }
}    // namespace nn::fs::CTR::MPCore::detail