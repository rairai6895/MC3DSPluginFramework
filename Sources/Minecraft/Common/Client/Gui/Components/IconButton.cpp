#include "IconButton.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x5D6B58
    IconButton::IconButton(MinecraftGame *minecraftGame, int id, int x, int y, int w, int h, const char *localizeKey, bool bigIcon) :
        GuiButton(minecraftGame, id, x, y, w, h, localizeKey, false, INT_MAX),
        mIcon(nullptr),
        mIconDraw(0, 0, 1, 1)
    {
        mIconScale = bigIcon ? 2 : 1;
        m0xBC      = 0;
        m0xC0      = false;
    }

    // FUN_0x5D67D4
    // +0xA4
    void IconButton::renderFace(int touchX, int touchY)
    {
        reinterpret_cast<void (*)(IconButton *, int, int)>(0x5D67D4)(this, touchX, touchY);
    }

    // 設定が悪いのか、テクスチャがバグったり、適用されなかったりする(呼ぶタイミングが悪いのかもしれない)
    // FUN_0x5D6A50
    void IconButton::setTexture(const ResourceLocation &resourceLocation, int u, int v, int w, int h, int p6, const IntRectangle &p7, const IntRectangle &p8, int p9, int p10, bool p11)
    {
        buildBackground(resourceLocation, p7, p8, p7, p9, p10, mWidth, mHeight);
        m0xBC             = p6;
        mIconDraw.mY      = (mHeight - mIconScale * h) / 2;
        mIconDraw.mHeight = mIconScale * h;
        m0xC0             = p11;
        mIconDraw.mWidth  = mIconScale * w;

        if (p6 == 0)
            mIconDraw.mX = mIconDraw.mY;
        else if (p6 == 1)
            mIconDraw.mX = (mWidth - mIconScale * w) / 2;
        else
            mIconDraw.mX = mWidth - w * mIconScale + mIconDraw.mY;

        mIcon = gstd::make_unique<Sprite>(mMinecraftGame, 0, 0, mIconScale * w, mIconScale * h, resourceLocation, u, v, w, h);
    }
}    // namespace MC3DSPluginFramework