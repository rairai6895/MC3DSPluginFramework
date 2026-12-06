#pragma once

#include "Texture.hpp"
#include "TextureContainer.hpp"

namespace MC3DSPluginFramework
{
    class TexturePair
    {
    public:
        // 0x1B3974
        TexturePair() :
            m0x98(0),
            m0x99(0)
        {
        }

        // FUN_0x11D4DC
        ~TexturePair();

        // FUN_0x714BB4
        bool isCreated() const
        {
            return m0x0.mTextureDescription.mIsCreated;
        }

        Texture          m0x0;
        TextureContainer mTextureContainer;    // +0x40
        char             m0x98;    //  TextureContainer側のか不明
        char             m0x99;    //  TextureContainer側のか不明 ファイルではなく動的に作ったテクスチャかの印
    };
}    // namespace MC3DSPluginFramework