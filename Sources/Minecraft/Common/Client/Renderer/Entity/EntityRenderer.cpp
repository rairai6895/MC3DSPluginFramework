#include "EntityRenderer.hpp"
#include "EntityRenderDispatcher.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x25E06C
    EntityRenderer::EntityRenderer(EntityRenderDispatcher *entityRenderDispatcher, TextureGroup *textures, char p3) :
        m0x5C(p3),
        m0x60(0),
        m0x64((RenderMaterialGroup *)0xAC4250, "entity_alphatest"),
        m0x70((RenderMaterialGroup *)0xAC4250, "entity_alphatest_glint"),
        m0x7C(*textures, *(ResourceLocation *)0xAC41D0),
        mTextures(textures)
    {
    }

    // FUN_0x389D20
    // +0xC
    void EntityRenderer::vFunc0xC()
    {
        BaseEntityRenderer::vFunc0xC();
    }

    // FUN_0x25DE88
    // +0x14
    Vec3<float> EntityRenderer::vFunc0x14()
    {
        return *(Vec3<float> *)0xAC38E8;    // FUN_0x4490E4
    }

    // FUN_0x44906C
    // +0x18
    Font *EntityRenderer::_getFont()
    {
        return mEntityRenderDispatcher->getFont();
    }

    // FUN_0x25E064
    // +0x1C
    bool EntityRenderer::_isRealityFullVRMode()
    {
        return false;
    }

    // FUN_0x25E00C
    // +0x28
    void EntityRenderer::vFunc0x28()
    {
        return;
    }

    // FUN_0x25E008
    // +0x30
    void EntityRenderer::vFunc0x30()
    {
        return;
    }

    // FUN_0x25E060
    // +0x34
    void EntityRenderer::vFunc0x34()
    {
        return;
    }
}    // namespace MC3DSPluginFramework