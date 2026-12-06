#pragma once

#include "../UniqueID.hpp"
#include "Minecraft/Common/Client/Gui/Components/SkinRenderer.hpp"
#include "Minecraft/gstd/gstd_string.hpp"
#include "UUID.hpp"

namespace MC3DSPluginFramework
{
    class PlayerListEntry
    {
    public:
        UniqueID                  mUniqueId;    // +0x0
        UUID                      mUUID;    // +0x8
        gstd::string              mName;    // +0x18
        gstd::string              mSkin;    // +0x1C
        SkinRenderer_UnknownClass m0x20;
    };
}    // namespace MC3DSPluginFramework