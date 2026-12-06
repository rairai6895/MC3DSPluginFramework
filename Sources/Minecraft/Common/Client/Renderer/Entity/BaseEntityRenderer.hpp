#pragma once

#include "EntityShaderManager.hpp"
#include "Minecraft/Common/World/Phys/Vec3.hpp"
#include "Minecraft/src-deps/Core/Math/Color.hpp"

namespace MC3DSPluginFramework
{
    class Font;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\renderer\\renderer\\BaseEntityRenderer.cpp"
    class BaseEntityRenderer : public EntityShaderManager
    {
        USE_GAME_ALLOCATOR
    public:
        BaseEntityRenderer();
        ~BaseEntityRenderer() override = default;
        virtual void vFunc0xC();

        // FUN_0x389E38
        // +0x10
        virtual void _renderTextInternal(const gstd::string &str, const Vec3<float> &, const Color &, MaterialPtr *, MaterialPtr *, const Color &);

        virtual Vec3<float> vFunc0x14()            = 0;    // +0x14
        virtual Font       *_getFont()             = 0;    // +0x18
        virtual bool        _isRealityFullVRMode() = 0;    // +0x1C

    protected:
        // 0x9B9324

        MaterialPtr m0x34;
        MaterialPtr m0x40;
        MaterialPtr m0x4C;
    };
}    // namespace MC3DSPluginFramework