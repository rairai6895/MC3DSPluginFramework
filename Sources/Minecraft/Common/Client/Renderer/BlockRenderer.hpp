#pragma once

#include "Minecraft/Common/CommonTypes.hpp"

namespace MC3DSPluginFramework
{
    class RenderMaterialGroup;
    class Tessellator;

    class BlockRenderer
    {
    public:
        BlockRenderer(Tessellator &tessellator, int p2);

        static bool canRender(int shape);

    private:
        unknown_t<0xDE18> mField;
    };
}    // namespace MC3DSPluginFramework