#pragma once

#include "Minecraft/src-deps/Renderer/MaterialPtr.hpp"

namespace MC3DSPluginFramework
{
    class Entity;

    class EntityShaderManager
    {
        USE_GAME_ALLOCATOR
    public:
        EntityShaderManager();
        virtual ~EntityShaderManager() = default;

        // FUN_0x6FE5A0
        virtual void _getOverlayColor(Entity *p1, float p2) const;

    protected:
        // 0x9BC220

        MaterialPtr m0x4;
        MaterialPtr m0x10;
        MaterialPtr m0x1C;
        MaterialPtr m0x28;
    };
}    // namespace MC3DSPluginFramework