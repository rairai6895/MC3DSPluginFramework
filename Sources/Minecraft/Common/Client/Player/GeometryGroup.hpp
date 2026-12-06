#pragma once

#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class ResourcePackManager;

    class GeometryGroup
    {
        USE_GAME_ALLOCATOR
    public:
        GeometryGroup(ResourcePackManager *resourcePackManager);
        virtual ~GeometryGroup();

    private:
        // 0x9A4D40

        gstd::multimap<u32, unknown_t<0x38> *> m0x4;
        ResourcePackManager                   *mResourcePackManager;
        int                                    m0x24;
        int                                    m0x28;
        int                                    m0x2C;
        int                                    m0x30;
    };
}    // namespace MC3DSPluginFramework