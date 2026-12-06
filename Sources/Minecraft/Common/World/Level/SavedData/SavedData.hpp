#pragma once

#include "../../Entity/UniqueID.hpp"
#include "Minecraft/Common/NBT/CompoundTag.hpp"

namespace MC3DSPluginFramework
{
    class SavedData
    {
        USE_GAME_ALLOCATOR
    public:
        SavedData(UniqueID uuid);
        virtual ~SavedData() = default;    // FUN_0x68966C

        virtual void load(CompoundTag &tag) = 0;
        virtual void save(CompoundTag &tag) = 0;

        // 0x9D6CE0

        char         m0x4;
        gstd::string m0x8;
    };
}    // namespace MC3DSPluginFramework