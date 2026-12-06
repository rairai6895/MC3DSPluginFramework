#include "TextureGroup.hpp"
#include "Minecraft/Common/Resources/ResourceLocation.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x4F4038
    void TextureGroup::addEmptyTexture(const ResourceLocation &loc, int w, int h)
    {
        reinterpret_cast<void (*)(TextureGroup *, const ResourceLocation &, int, int)>(0x4F4038)(this, loc, w, h);
    }

    // FUN_0x4F3DFC
    void TextureGroup::unloadTexture(const ResourceLocation &loc)
    {
        reinterpret_cast<void (*)(TextureGroup *, const ResourceLocation &)>(0x4F3DFC)(this, loc);
    }

    // FUN_0x4F3F88
    TexturePair *TextureGroup::getTexturePair(const ResourceLocation &loc)
    {
        auto it = m_TexturePairMap.find(loc);
        return it == m_TexturePairMap.end() ? nullptr : &it->second;
    }
}    // namespace MC3DSPluginFramework