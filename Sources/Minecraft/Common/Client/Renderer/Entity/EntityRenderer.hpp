#pragma once

#include "BaseEntityRenderer.hpp"
#include "Minecraft/src-deps/Renderer/TexturePtr.hpp"

namespace MC3DSPluginFramework
{
    class EntityRenderDispatcher;

    class EntityRenderer : public BaseEntityRenderer
    {
        USE_GAME_ALLOCATOR
    public:
        EntityRenderer(EntityRenderDispatcher *entityRenderDispatcher, TextureGroup *textures, char p3);

        void         vFunc0xC() override;
        Vec3<float>  vFunc0x14() override;
        Font        *_getFont() override;
        bool         _isRealityFullVRMode() override;
        virtual void render(Entity *entity, const Vec3<float> &pos, float p3, float p4) = 0;
        virtual void vFunc0x24()                                                        = delete;
        virtual void vFunc0x28();
        virtual void vFunc0x2C() = delete;
        virtual void vFunc0x30();
        virtual void vFunc0x34();

    protected:
        // 0x9A9FBC

        EntityRenderDispatcher *mEntityRenderDispatcher;
        char                    m0x5C;
        float                   m0x60;
        MaterialPtr             m0x64;
        MaterialPtr             m0x70;
        TexturePtr              m0x7C;
        TextureGroup           *mTextures;
    };
}    // namespace MC3DSPluginFramework