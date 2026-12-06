#pragma once

#include "../IntRectangle.hpp"
#include "GuiButton.hpp"
#include "Minecraft/Common/Resources/ResourceLocation.hpp"
#include "Sprite.hpp"
#include <limits.h>

namespace MC3DSPluginFramework
{
    class Icon
    {
    public:
    private:
    };

    class IconButton : public GuiButton
    {
        USE_GAME_ALLOCATOR
    public:
        IconButton(MinecraftGame *minecraftGame, int id, int x, int y, int w, int h, const char *localizeKey, bool bigIcon);
        ~IconButton() override = default;

        void renderFace(int touchX, int touchY) override;
        void setTexture(const ResourceLocation &resourceLocation, int u, int v, int w, int h, int p6, const IntRectangle &p7, const IntRectangle &p8, int p9, int p10, bool p11);

    private:
        // 0x9D9F68

        gstd::unique_ptr<Sprite> mIcon;    // +0xA4
        IntRectangle             mIconDraw;    // +0xA8
        int                      mIconScale;    // +0xB8
        int                      m0xBC;    // +0xBC ラベルの表示の仕方のフラグ？
        bool                     m0xC0;    // +0xC0
    };
}    // namespace MC3DSPluginFramework