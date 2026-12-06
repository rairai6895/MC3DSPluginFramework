#pragma once

#include "EntityRenderer.hpp"
#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/src-deps/Renderer/MaterialPtr.hpp"
#include "Minecraft/src-deps/Renderer/TexturePtr.hpp"

namespace MC3DSPluginFramework
{
    class EntityRenderDispatcher;
    class BlockRenderer;
    class ItemInstance;
    class Tessellator;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\renderer\\entity\\ItemRenderer.cpp"
    class ItemRenderer : public EntityRenderer
    {
        USE_GAME_ALLOCATOR
    public:
        ItemRenderer(EntityRenderDispatcher *entityRenderDispatcher, TextureGroup *textures);
        ~ItemRenderer() override = default;    // FUN_0x1D4C5C

        void render(Entity *entity, const Vec3<float> &pos, float p3, float p4) override;

        void _loadItemGraphics();
        void renderGuiItem(float x, float y, const ItemInstance &item, int animFrame, bool forceGlint, float p6, float p7, float p8);
        void iconBlit(float x, float y, float w, float h, float brightness, float alpha, float scale, TexturePtr &tex, void *icon, int color, int mode);
        void fillRect(float x, float y, float w, float h, Tessellator &t, int color);
        void renderDurabilityBar(float x, float y, const ItemInstance &item, int scale);

        static ItemRenderer &getInstance();
        void                 createSingleton(EntityRenderDispatcher *entityRenderDispatcher, TextureGroup *textures);

    private:
        static inline gstd::unique_ptr<ItemRenderer> &instance      = *(gstd::unique_ptr<ItemRenderer> *)0xA32288;
        static inline gstd::vector<TexturePtr>       &mItemGraphics = *(gstd::vector<TexturePtr> *)0xAC39C0;

        // 0x9A0C90

        gstd::unique_ptr<BlockRenderer> mBlockRenderer;    // +0xA0
        float                           mRandomFloats[16];    // +0xA4
        bool                            mInitialized;    // +0xE4
        MaterialPtr                     m0xE8;
        MaterialPtr                     m0xF4;
        MaterialPtr                     m0x100;
        MaterialPtr                     m0x10C;
        MaterialPtr                     m0x118;
        MaterialPtr                     m0x124;
        MaterialPtr                     m0x130;
        TexturePtr                      m0x13C;
    };
}    // namespace MC3DSPluginFramework