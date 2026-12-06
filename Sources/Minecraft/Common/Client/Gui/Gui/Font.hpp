#pragma once

#include "Minecraft/Common/Platform/AppPlatformListener.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/src-deps/Core/Math/Color.hpp"

namespace MC3DSPluginFramework
{
    class MaterialPtr;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\gui\\gui\\Font.cpp"
    class Font : public AppPlatformListener
    {
        USE_GAME_ALLOCATOR
    public:
        void draw(const gstd::string &str, float x, float y, const Color &color, u32 unknown1, u32 unknown2, MaterialPtr *unknown3, u32 unknown4);
        void drawRaw(const gstd::string &str, float x, float y, const Color &color, u32 unknown1, u32 unknown2, u32 unknown3, u32 unknown4);
        void drawWithShadow(const gstd::string &str, float x, float y, float shadowXyOffset, const Color &color, bool unknown1, u32 unknown2);
        void drawWithShadow(const gstd::string &str, float x, float y, const Color &color, u32 unknown2);
        int  getTextWidth(const gstd::string &str, bool unknown1, float unknown2);
        int  getTextHeight(const gstd::string &str, int maxWidth, int unknown2);
        int  getTextHeight(const gstd::string &str);

    private:
    };
}    // namespace MC3DSPluginFramework