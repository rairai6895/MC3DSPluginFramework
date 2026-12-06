#pragma once

#include "Minecraft/src-deps/Core/Math/Color.hpp"

namespace MC3DSPluginFramework
{
    class ShaderColor
    {
    public:
        static inline ShaderColor &currentShaderColor = *(ShaderColor *)0xB2DD40;

        // FUN_0x1A9948
        inline void setColor(const Color &c)
        {
            mColor = c;
            m0x10  = 1;
        }

    private:
        Color mColor;    // +0x0
        bool  m0x10;    // +0x10
    };
}    // namespace MC3DSPluginFramework