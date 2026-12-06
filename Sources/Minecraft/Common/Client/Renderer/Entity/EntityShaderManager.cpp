#include "EntityShaderManager.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x3BC9D8
    EntityShaderManager::EntityShaderManager() :
        m0x4((RenderMaterialGroup *)0xAC4250, "entity"),
        m0x10((RenderMaterialGroup *)0xAC4250, "entity_alphatest"),
        m0x1C((RenderMaterialGroup *)0xAC4250, "entity_static"),
        m0x28((RenderMaterialGroup *)0xAC4250, "entity_map")
    {
    }
}    // namespace MC3DSPluginFramework