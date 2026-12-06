#pragma once

#include "TexturePair.hpp"

namespace MC3DSPluginFramework
{
    class ResourceLocation;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\Renderer\\TextureGroup.cpp"
    class TextureGroup
    {
    public:
        void addEmptyTexture(const ResourceLocation &loc, int w, int h);
        void unloadTexture(const ResourceLocation &loc);

        TexturePair *getTexturePair(const ResourceLocation &loc);

    private:
        gstd::map<ResourceLocation, TexturePair> m_TexturePairMap;    // +0x0
        int                                      m0x1C;    // +0x1C
        gstd::vector<unknown_t<>>                m0x20;    // +0x20
        gstd::vector<unknown_t<0x98> *>          m_DynamicTextures;    // +0x2C
        gstd::vector<unknown_t<>>                m0x38;    // +0x38
    };
}    // namespace MC3DSPluginFramework