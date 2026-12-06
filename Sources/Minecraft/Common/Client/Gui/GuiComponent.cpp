#include "GuiComponent.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x6CFEC0
    void GuiComponent::fill(float x1, float y1, float x2, float y2, const Color &color)
    {
        auto &t = Tessellator::instance;

        t.begin(4);
        t.color(color);
        t.vertex(x1, y2, 0);
        t.vertex(x2, y2, 0);
        t.vertex(x2, y1, 0);
        t.vertex(x1, y1, 0);
        t.draw(Materials::ui_fill_gradient);
    }

    // FUN_0x6CFF68
    void GuiComponent::fill(int x1, int y1, int x2, int y2, const Color &color)
    {
        fill((float)x1, (float)y1, (float)x2, (float)y2, color);
    }

    // FUN_0x28B448
    void GuiComponent::fillGradient(int x1, int y1, int x2, int y2, const Color &color1, const Color &color2)
    {
        auto &t = Tessellator::instance;

        t.begin(4);
        t.color(color1);
        t.vertex(x2, y1, 0);
        t.vertex(x1, y1, 0);
        t.color(color2);
        t.vertex(x1, y2, 0);
        t.vertex(x2, y2, 0);
        t.draw(Materials::ui_fill_gradient);
    }

    // FUN_0x28C580
    void GuiComponent::outline(int x1, int y1, int x2, int y2, const Color &color, int offset)
    {
        fill(x1, y1, x2, y1 + offset, color);
        fill(x1, y2 - offset, x2, y2, color);
        fill(x1, y1, x1 + offset, y2, color);
        fill(x2 - offset, y1, x2, y2, color);
    }

    // FUN_0x28B970
    void GuiComponent::drawCenteredString(Font *font, gstd::string str, int x, int y, const Color &color, bool unknown)
    {
        int w = font->getTextWidth(str, false, 1.f);
        font->drawWithShadow(str, (x - w / 2), (y + 5), 1.f, color, unknown, 0);
    }

    void GuiComponent::blit(TexturePtr &texturePtr, int x, int y, int u, int v, int w, int h, int texWidth, int texHeight, MaterialPtr *materialPtr)
    {
        using sig = void (*)(GuiComponent *, TexturePtr &, int, int, int, int, int, int, int, int, MaterialPtr *);
        sig(0x28BD18)(this, texturePtr, x, y, u, v, w, h, texWidth, texHeight, materialPtr);
    }

    // FUN_0x6CFD8C
    void GuiComponent::rectUV(float x, float y, float w, float h, float u, float v, float uw, float vh, float texW, float texH)
    {
        constexpr float z = 0.0f;

        if (uw == 0.0f)
            uw = w;
        if (vh == 0.0f)
            vh = h;

        const float u0 = u / texW;
        const float u1 = (u + uw) / texW;
        const float v0 = v / texH;
        const float v1 = (v + vh) / texH;

        Tessellator &t = Tessellator::instance;
        t.vertexUV(x, y + h, z, u0, v1);
        t.vertexUV(x + w, y + h, z, u1, v1);
        t.vertexUV(x + w, y, z, u1, v0);
        t.vertexUV(x, y, z, u0, v0);
    }

    // FUN_0x28C61C
    GuiComponent &GuiComponent::getInstance()
    {
        if (!mInstance)
            mInstance = gstd::make_unique<GuiComponent>();

        return *mInstance;
    }

    // FUN_0x6CFE70
    MaterialPtr &GuiComponent::getMaterialPtr(int index)
    {
        return Materials::materials[index];
    }

    void GuiComponent::drawRect(int x, int y, int w, int h, const Color &color)
    {
        fill(x, y, x + w, y + h, color);
    }

    void GuiComponent::drawGradientRect(int x, int y, int w, int h, const Color &color1, const Color &color2)
    {
        fillGradient(x, y, x + w, y + h, color1, color2);
    }
}    // namespace MC3DSPluginFramework