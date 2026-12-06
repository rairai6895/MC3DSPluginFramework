#include "ItemRenderer.hpp"
#include "../../Gui/GuiComponent.hpp"
#include "../BlockRenderer.hpp"
#include "../Renderer/Tessellator.hpp"
#include "Minecraft/Common/World/Item/Item.hpp"
#include "Minecraft/Common/World/Item/ItemInstance.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x1D4974
    ItemRenderer::ItemRenderer(EntityRenderDispatcher *entityRenderDispatcher, TextureGroup *textures) :
        EntityRenderer(entityRenderDispatcher, textures, 0),
        mBlockRenderer(gstd::make_unique<BlockRenderer>(Tessellator::instance, 0)),
        mInitialized(false),
        m0xE8((RenderMaterialGroup *)0xAC41E8, "ui_fill_color"),
        m0xF4((RenderMaterialGroup *)0xAC41E8, "ui_textured"),
        m0x100((RenderMaterialGroup *)0xAC41E8, "ui_texture_and_color_tint"),
        m0x10C((RenderMaterialGroup *)0xAC41E8, "ui_fill_stencil"),
        m0x118((RenderMaterialGroup *)0xAC41E8, "ui_item_glint"),
        m0x124((RenderMaterialGroup *)0xAC4250, "entity_alphatest_change_color"),
        m0x130((RenderMaterialGroup *)0xAC4250, "enchanted_leather_armor"),
        m0x13C(*textures, ResourceLocation("textures/gui/icons", 0))
    {
        if (!mInitialized)
        {
            for (auto &mF : mRandomFloats)
            {
                auto Mth_random = reinterpret_cast<float (*)()>(0x57F478);
                mF              = Mth_random() * 2.f - 1;
            }

            m0x60        = 1.05f;
            mInitialized = true;
        }
    }

    // FUN_0x1D3CC4
    // +0x20
    void ItemRenderer::render(Entity *entity, const Vec3<float> &pos, float p3, float p4)
    {
        reinterpret_cast<void (*)(ItemRenderer *, Entity *, const Vec3<float> &, float, float)>(0x1D3CC4)(this, entity, pos, p3, p4);
    }

    // FUN_0x1D313C
    void ItemRenderer::_loadItemGraphics()
    {
        reinterpret_cast<void (*)(ItemRenderer *)>(0x1D313C)(this);
    }

    // FUN_0x1D2F28
    void ItemRenderer::renderGuiItem(float x, float y, const ItemInstance &item, int animFrame, bool forceGlint, float p6, float p7, float p8)
    {
        int shape = item.getShape();

        if (!BlockRenderer::canRender(shape) || !item.mBlock)
        {
            if (!item.mItem)
                return;

            int color = item.mBlock ? (item.mBlock->vFunc0x15C(item.getAuxValue()) & 0xFFFFFF)
                                    : item.mItem->getColor(item).toARGB();

            bool  glint   = forceGlint || item.hasGlint();
            void *icon    = item.getIcon(animFrame, 0);
            int   yOffset = item.mItem->vFunc0xF8();

            ItemRenderer::getInstance()._loadItemGraphics();

            iconBlit(x - 1.f, yOffset + y + 1.f, 16.f, 16.f, p7, p6, p8, mItemGraphics[item.getId()], icon, color, glint);
        }
        else
        {
            using sig = void (*)(ItemRenderer *, float, float, int, const ItemInstance &, int, int, float, float, float);
            sig(0x1D3828)(this, x, y, 6, item, 0, 1, p7, p6, p8);    // 立体描画
        }
    }

    // FUN_1D4614
    void ItemRenderer::fillRect(float x, float y, float w, float h, Tessellator &t, int color)
    {
        t.begin(4);
        t.color(color);
        const float z = 0;
        t.vertex(x, y, z);
        t.vertex(x, y + h, z);
        t.vertex(x + w, y + h, z);
        t.vertex(x + w, y, z);
        t.draw(GuiComponent::getInstance().getMaterialPtr(2));
    }

    // FUN_0x1D46CC
    void ItemRenderer::iconBlit(float x, float y, float w, float h, float brightness, float alpha, float scale, TexturePtr &tex, void *icon, int color, int mode)
    {
        Tessellator &t = Tessellator::instance;
        t.begin(4);

        if (color == 0xFFFFFFFF)
        {
            t.color(brightness, brightness, brightness, alpha);
        }
        else
        {
            constexpr float k = 1.f / 255.f;
            Color           c;
            c.r = std::clamp(((color >> 16) & 0xFF) * k * brightness, 0.f, 1.f);
            c.g = std::clamp(((color >> 8) & 0xFF) * k * brightness, 0.f, 1.f);
            c.b = std::clamp((color & 0xFF) * k * brightness, 0.f, 1.f);
            c.a = alpha;
            t.color(c);
        }

        const float dx = w * 0.5f * (scale - 1.f);
        const float dy = h * 0.5f * (scale - 1.f);
        const float l = x - dx, r = x + w + dx;
        const float top = y - dy, bot = y + h + dy;

        float *uv = reinterpret_cast<float *>(icon);
        t.vertexUV(l, bot, 0.f, uv[0], uv[3]);
        t.vertexUV(r, bot, 0.f, uv[2], uv[3]);
        t.vertexUV(r, top, 0.f, uv[2], uv[1]);
        t.vertexUV(l, top, 0.f, uv[0], uv[1]);

        switch (mode)
        {
            case 0:    // 通常
                t.draw(m0x100, tex);
                break;
            case 1:    // グリント
                reinterpret_cast<void (*)(ItemRenderer *, float *)>(0x3BC664)(this, uv);
                t.draw(m0x118, tex, m0x7C, m0x7C);
                break;
            case 2:    // テクスチャ指定なし
                t.draw(m0x10C);
                break;
        }
    }

    void ItemRenderer::renderDurabilityBar(float x, float y, const ItemInstance &item, int scale)
    {
        if (item.isNull() || !item.isDamaged())
            return;

        const float damage    = item.getAuxValue();
        const float maxDamage = item.getMaxDamage();
        const float s         = scale;

        const float barW = gstd::truncf(10.f - damage * 10.f / maxDamage);    // 0〜10
        const int   v    = gstd::truncf(255.5f - damage * 255.f / maxDamage);    // 0〜255(四捨五入相当)

        Tessellator &t  = Tessellator::instance;
        float        bx = x + s * 3.f;
        float        by = y + s * 12.f;

        fillRect(bx + 1.f, by, 2.f + s * 10.f, 4.f, t, 0x000000);    // 黒い下地
        bx += 2.f;
        by += 1.f;
        fillRect(bx, by, s * 10.f, 2.f, t, (((255 - v) / 4) << 16) | 0x3F00);    // 暗い満タン分
        fillRect(bx, by, barW * s, 2.f, t, ((255 - v) << 16) | (v << 8));    // 残り耐久
    }

    // FUN_0x1D2E04
    ItemRenderer &ItemRenderer::getInstance()
    {
        ASSERT(instance, "createSingleton must be called before referencing.");
        return *instance;
    }

    // FUN_0x1D2EA0
    void ItemRenderer::createSingleton(EntityRenderDispatcher *entityRenderDispatcher, TextureGroup *textures)
    {
        if (!instance)
            instance = gstd::make_unique<ItemRenderer>(entityRenderDispatcher, textures);
    }
}    // namespace MC3DSPluginFramework