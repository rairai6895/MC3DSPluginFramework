#include "BlockRenderer.hpp"

namespace MC3DSPluginFramework
{
    BlockRenderer::BlockRenderer(Tessellator &tessellator, int p2)
    {
        reinterpret_cast<void (*)(BlockRenderer *, Tessellator &, int)>(0x30AE78)(this, tessellator, p2);
    }

    // FUN_0x30AC18
    bool BlockRenderer::canRender(int shape)
    {
        if (shape == 0x2b || shape == 0x4d ||
            shape == 0 || shape == 0x43 ||
            shape == 0x44 || shape == 0xd ||
            shape == 10 || shape == 0xb ||
            shape == 0x15 || shape == 0x20 ||
            shape == 0x16 || shape == 0x1f ||
            shape == 0x1a || shape == 0x4b ||
            shape == 0x4c || shape == 0x4e ||
            shape == 0x4f || shape == 0x2c ||
            shape == 0x51 || shape == 0x30 ||
            shape == 0x53 || shape == 0x54 ||
            shape == 0x55 || shape == 0x56)
        {
            return true;
        }

        return false;
    }
}    // namespace MC3DSPluginFramework