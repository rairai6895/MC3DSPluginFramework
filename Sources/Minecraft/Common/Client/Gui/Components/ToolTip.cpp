#include "ToolTip.hpp"
#include "../../Game/MinecraftGame.hpp"
#include "NinePatch.hpp"

namespace MC3DSPluginFramework
{
    ToolTip::ToolTip(MinecraftGame *minecraftGame, int x, int y, int textX, int textY, const gstd::string &p6) :
        HudComponent(minecraftGame, x, y),
        mTextX(textX),
        mTextY(textY),
        m0x60(0),
        m0x64(0),
        m0x68(0),
        m0x6C(0),
        m0x70(p6),
        m0x74(0)
    {
        FUN_0033eb5c();
    }

    // FUN_0x33E5E0
    void ToolTip::setCoordinate(const gstd::string &str)
    {
        m0x70 = str;
        m0x6C = !str.empty();
    }

    // FUN_0x33E2C4
    void ToolTip::updateText(const gstd::string &str)
    {
        if (!m0x30.empty())
            mTipText = m0x30[0];

        m0x64 = 0;
        m0x68 = 0;
        m0x60 = 0;
        m0x74 = 0;

        m0x30.erase(m0x30.begin(), m0x30.end());
        m0x30.push_back(str);
    }

    // FUN_0x33E368
    void ToolTip::addLine(const gstd::string &line)
    {
        m0x30.push_back(line);
    }

    void ToolTip::FUN_0033eb5c()
    {
        NinePatchFactory builder(mMinecraftGame->getTextures(), ResourceLocation("textures/gui/spritesheet", 0));
        m0x28 = builder.createSymmetrical(IntRectangle(56, 168, 8, 8), 2, 2, mTextX, mTextY);
        m0x2C = builder.createSymmetrical(IntRectangle(64, 168, 8, 8), 3, 3, mTextX, mTextY - 4.f);
    }
}    // namespace MC3DSPluginFramework