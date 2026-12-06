#include "HudComponent.hpp"

namespace MC3DSPluginFramework
{
    // 0x34DDE4
    HudComponent::HudComponent(MinecraftGame *minecraftGame, int x, int y) :
        GuiComponent(), mMinecraftGame(minecraftGame), mX(x), mY(y) {}

    // FUN_0x34DDD4
    void HudComponent::tick()
    {
        ++mTick;
    }

    // FUN_0x28B9FC
    void HudComponent::render(TexturePtr &texp, const gstd::vector<Vertex> &uvs)
    {
        Tessellator &t = Tessellator::instance;
        t.begin(uvs.size() * 4);

        for (auto &d : uvs)
        {
            float u_left   = d.pos.mWidth;
            float u_right  = d.pos.mWidth + (d.uv.mWidth) ? d.uv.mWidth : d.uv.mX;
            float v_top    = d.pos.mHeight;
            float v_bottom = d.pos.mHeight + (d.uv.mHeight) ? d.uv.mHeight : d.uv.mY;

            constexpr float scale = 1.f / 256.f;
            float           su1   = u_left * scale;
            float           su2   = u_right * scale;
            float           sv1   = v_top * scale;
            float           sv2   = v_bottom * scale;

            t.vertexUV(d.pos.mX, d.pos.mX + d.uv.mY, 0.0f, su1, sv2);
            t.vertexUV(d.pos.mX + d.uv.mX, d.pos.mX + d.uv.mY, 0.0f, su2, sv2);
            t.vertexUV(d.pos.mX + d.uv.mX, d.pos.mY, 0.0f, su2, sv1);
            t.vertexUV(d.pos.mX, d.pos.mY, 0.0f, su1, sv1);
        }

        t.draw(Materials::ui_textured, texp);
    }
}    // namespace MC3DSPluginFramework