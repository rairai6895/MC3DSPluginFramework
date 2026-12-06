#pragma once

#include "Minecraft/Common/Resources/ResourceLocation.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\effect\\MobEffect.cpp"
    class MobEffect
    {
    public:
        static inline ResourceLocation &mEffectIcons = *reinterpret_cast<ResourceLocation *>(0xAC05C4);    // textures/gui/effectIcons
    private:
    };
}    // namespace MC3DSPluginFramework