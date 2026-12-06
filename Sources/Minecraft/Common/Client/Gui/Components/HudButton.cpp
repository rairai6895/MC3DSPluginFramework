#include "HudButton.hpp"
#include "Minecraft/src-deps/Renderer/MatrixStack.hpp"
#include "Sprite.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x5DA1D8
    HudButton::HudButton(MinecraftGame *minecraftGame, int id, int x, int y, int w, int h, int p7) :
        GuiButton(minecraftGame, id, x, y, w, h, "", false, INT32_MAX),
        m0xA4(p7),
        m0xB0(0),
        m0xB4(0)
    {
    }

    // FUN_0x5D9EB0
    // +0xA4
    void HudButton::renderFace(int touchX, int touchY)
    {
        bool u = !mActive || isPressed(touchX, touchY);

        MatrixStack::Ref ref = MatrixStack::View.push();
        (*ref).translate(mX + m0xB0 + u, mY + m0xB4 + u, 0.f);

        (mActive ? m0xA8 : m0xAC)->render();
    }

    // FUN_0x5D9FA8
    HudButton &HudButton::configureSkin(const ResourceLocation &loc, const ResourceLocation &loc2, const IntRectangle &p3, const IntRectangle &p4, const IntRectangle &src1, const IntRectangle &src2, const IntRectangle &src3, int xCutAt, int yCutAt, int w, int h)
    {
        int scale = 1;
        buildBackground(loc2, src1, src2, src3, xCutAt, yCutAt, mWidth, mHeight);

        if (w != 0)
        {
            scale    = 0;
            int p3W  = p3.mWidth;
            int p3H  = p3.mHeight;
            int btnW = mWidth;
            int btnH = mHeight;

            while (true)
            {
                scale++;
                h += 4;
                int remW = btnW - h - p3W * scale;
                int remH = btnH - h - p3H * scale;

                if (p3W <= remW && p3H <= remH)
                    continue;

                break;
            };
        }

        int iconWidth  = p3.mWidth * scale;
        int iconHeight = p3.mHeight * scale;

        m0xA8 = gstd::make_unique<Sprite>(mMinecraftGame, 0, 0, iconWidth, iconHeight, loc, p3.mX, p3.mY, p3.mWidth, p3.mHeight);
        m0xAC = gstd::make_unique<Sprite>(mMinecraftGame, 0, 0, p4.mWidth * scale, p4.mHeight * scale, loc, p4.mX, p4.mY, p4.mWidth, p4.mHeight);

        switch (m0xA4)
        {
            case 0:
            case 1:
            case 2:
                m0xB4 = h;
                break;
            case 3:
            case 4:
            case 5:
                m0xB4 = mHeight - iconHeight / 2;
                break;
            case 6:
            case 7:
            case 8:
                m0xB4 = mHeight - iconHeight + h;
                break;
            default:
                m0xB4 = 0;
                break;
        }

        switch (m0xA4)
        {
            case 0:
            case 3:
            case 6:
                m0xB0 = h;
                break;
            case 1:
            case 4:
            case 7:
                m0xB0 = mWidth - iconWidth / 2;
                break;
            case 2:
            case 5:
            case 8:
                m0xB0 = mWidth - iconWidth + h;
                break;
            default:
                m0xB0 = 0;
                break;
        }

        return *this;
    }
}    // namespace MC3DSPluginFramework