#pragma once

#include "GuiButton.hpp"

namespace MC3DSPluginFramework
{
    class HudButton : public GuiButton
    {
        USE_GAME_ALLOCATOR
    public:
        HudButton(MinecraftGame *minecraftGame, int id, int x, int y, int w, int h, int p7);
        ~HudButton() override;

        void renderFace(int touchX, int touchY) override;

        HudButton &configureSkin(const ResourceLocation &loc, const ResourceLocation &loc2, const IntRectangle &p3, const IntRectangle &p4, const IntRectangle &src1, const IntRectangle &src2, const IntRectangle &src3, int xCutAt, int yCutAt, int w, int h);

    private:
        // 0x9DA680

        int                      m0xA4;    // +0xA4
        gstd::unique_ptr<Sprite> m0xA8;    // +0xA8
        gstd::unique_ptr<Sprite> m0xAC;    // +0xAC
        int                      m0xB0;    // +0xB0
        int                      m0xB4;    // +0xB4
    };
}    // namespace MC3DSPluginFramework