#include "BaseEntityRenderer.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x38A61C
    BaseEntityRenderer::BaseEntityRenderer() :
        m0x34((RenderMaterialGroup *)0xAC41E8, "name_tag"),
        m0x40((RenderMaterialGroup *)0xAC41E8, "name_tag_depth_tested"),
        m0x4C((RenderMaterialGroup *)0xAC41E8, "name_text_depth_tested")
    {
    }
}    // namespace MC3DSPluginFramework