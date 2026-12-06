#include "Font.hpp"

namespace MC3DSPluginFramework
{
    void Font::draw(const gstd::string &str, float x, float y, const Color &color, u32 unknown1, u32 unknown2, MaterialPtr *unknown3, u32 unknown4)
    {
        reinterpret_cast<void (*)(Font *, float, float, const gstd::string &, const Color &, u32, u32, MaterialPtr *, u32)>(0x55DA20)(this, x, y, str, color, unknown1, unknown2, unknown3, unknown4);
    }

    void Font::drawRaw(const gstd::string &str, float x, float y, const Color &color, u32 unknown1, u32 unknown2, u32 unknown3, u32 unknown4)
    {
        reinterpret_cast<void (*)(Font *, float, float, const gstd::string &, const Color &, u32, u32, u32, u32)>(0x55BC6C)(this, x, y, str, color, unknown1, unknown2, unknown3, unknown4);
    }

    void Font::drawWithShadow(const gstd::string &str, float x, float y, float shadowXyOffset, const Color &color, bool unknown1, u32 unknown2)
    {
        reinterpret_cast<void (*)(Font *, float, float, float, const gstd::string &, const Color &, bool, u32)>(0x55BB84)(this, x, y, shadowXyOffset, str, color, unknown1, unknown2);
    }

    // FUN_0x55B7BC
    void Font::drawWithShadow(const gstd::string &str, float x, float y, const Color &color, u32 unknown2)
    {
        drawWithShadow(str, x, y, 1.f, color, true, unknown2);
    }

    int Font::getTextWidth(const gstd::string &str, bool unknown1, float unknown2)
    {
        return reinterpret_cast<int (*)(Font *, const gstd::string &, bool, float)>(0x71AD28)(this, str, unknown1, unknown2);
    }

    int Font::getTextHeight(const gstd::string &str, int maxWidth, int unknown2)
    {
        return reinterpret_cast<int (*)(Font *, const gstd::string &, int, int)>(0x55BEEC)(this, str, maxWidth, unknown2);
    }

    int Font::getTextHeight(const gstd::string &str)
    {
        return reinterpret_cast<int (*)(Font *, const gstd::string &)>(0x55BE10)(this, str);
    }
}    // namespace MC3DSPluginFramework