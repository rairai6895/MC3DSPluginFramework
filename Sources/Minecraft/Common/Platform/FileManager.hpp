#pragma once

#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/src-deps/3DS/nn/fs/CTR/MPCore/detail/fs_FileBase.hpp"
#include "Minecraft/src-deps/3DS/nn/fs/CTR/MPCore/detail/fs_FileServerArchive.hpp"
#include "Minecraft/src-deps/3DS/nn/fs/CTR/MPCore/detail/fs_IArchive.hpp"
#include "Minecraft/src-deps/3DS/nn/fs/CTR/MPCore/detail/fs_IFile.hpp"

namespace MC3DSPluginFramework::FileManager
{
    // FUN_0x1226FC
    Result _TryInitialize(nn::fs::CTR::MPCore::detail::FileBase **file, const wchar_t *path, int mode)
    {
        Result res = 0xC8804465;

        if (auto archive = nn::fs::CTR::MPCore::detail::FindArchive(path))
        {
            nn::fslow::LowPath                  lowPath(path);
            nn::fs::CTR::MPCore::detail::IFile *ifile;
            res = archive->OpenFile(&ifile, lowPath, mode);

            if ((res & 0x80000000) == 0)
                (*file)->mIFile = ifile;
        }

        return res;
    }

    // FUN_0x132844
    Result _TryInitialize(nn::fs::CTR::MPCore::detail::IDirectory **directory, const wchar_t *path)
    {
        Result res = 0xC8804465;

        if (auto archive = nn::fs::CTR::MPCore::detail::FindArchive(path))
        {
            nn::fslow::LowPath                       lowPath(path);
            nn::fs::CTR::MPCore::detail::IDirectory *idirectory;
            res = archive->OpenDirectory(&idirectory, lowPath);

            if ((res & 0x80000000) == 0)
                *directory = idirectory;
        }

        return res;
    }

    // FUN_0x4AC6E8
    Result _TryCreateFile(const wchar_t *path, s64 size)
    {
        Result res = 0xC8804465;

        if (auto archive = nn::fs::CTR::MPCore::detail::FindArchive(path))
        {
            nn::fslow::LowPath lowPath(path);
            res = archive->CreateFile(lowPath, size);
        }

        return res;
    }

    // FUN_0x1328D0
    Result _TryCreateDirectory(const wchar_t *path)
    {
        Result res = 0xC8804465;

        if (auto archive = nn::fs::CTR::MPCore::detail::FindArchive(path))
        {
            nn::fslow::LowPath lowPath(path);
            res = archive->CreateDirectory(lowPath);
        }

        return res;
    }

    // FUN_0x4AC764
    Result FileManager::_TryDeleteFile(const wchar_t *path)
    {
        Result res = 0xC8804465;

        if (auto archive = nn::fs::CTR::MPCore::detail::FindArchive(path))
        {
            nn::fslow::LowPath lowPath(path);
            res = archive->DeleteFile(lowPath);
        }

        return res;
    }

    // FUN_0x1288B8
    Result FileManager::_TryDeleteDirectory(const wchar_t *path)
    {
        Result res = 0xC8804465;

        if (auto archive = nn::fs::CTR::MPCore::detail::FindArchive(path))
        {
            nn::fslow::LowPath lowPath(path);
            res = archive->DeleteDirectory(lowPath);
        }

        return res;
    }

    // FUN_0x4AC7D0
    Result FileManager::_TryRenameFile(const wchar_t *path, const wchar_t *newPath)
    {
        Result res      = 0xC8804465;
        auto   archive1 = nn::fs::CTR::MPCore::detail::FindArchive(path);
        auto   archive2 = nn::fs::CTR::MPCore::detail::FindArchive(newPath);

        if (archive1 && archive2)
        {
            res = 0xE0C046F8;

            if (archive1 == archive2)
            {
                using LP = nn::fslow::LowPath;
                res      = archive1->RenameFile(LP(path), LP(newPath));
            }
        }

        return res;
    }

    class Wrap
    {
    public:
        // format = header:text
        struct Line
        {
            gstd::string mHeader;    // key?
            gstd::string mText;
        };

        static void write(const gstd::string &file, const gstd::vector<Line> line)
        {
            reinterpret_cast<void (*)(const gstd::string &, const gstd::vector<Line>)>(0x1DFFAC)(file, line);
        }
    };
}    // namespace MC3DSPluginFramework::FileManager