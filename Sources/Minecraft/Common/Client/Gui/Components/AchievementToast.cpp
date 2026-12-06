#include "AchievementToast.hpp"
#include "../GuiData.hpp"
#include "../Screens/HudScreen.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Locale/Language.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x5D5C44
    AchievementToast::AchievementToast(HudScreen &hudScreen, MinecraftGame *minecraftGame, int p3, float p4) :
        HudComponent(minecraftGame, 0, 0),
        m0x24(I18n::get("achievement.unlocked")),
        m0x28(minecraftGame->getDefaultFont().getTextWidth(m0x24, false, 1.f)),
        m0x30(0),
        mHudScreen(&hudScreen),
        m0x3C(p3),
        m0x40(p4),
        m0x44(0),
        m0x45(0),
        m0x48(0.f),
        m0x4C(0.f),
        m0x50(0.f),
        m0x54(1.f),
        mIsKorean(0)
    {
        FUN_005d57f0();
    }

    void AchievementToast::FUN_005d57f0()
    {
        NinePatchFactory builder(mMinecraftGame->getTextures(), ResourceLocation("textures/gui/spritesheet", 0));

        float w = mIsKorean == 0 ? 214.f : 274.f;
        m0x38   = builder.createSymmetrical(IntRectangle(88, 168, 8, 8), 3, 3, w, 64.f);

        u32 unknown = (u32)(mIsKorean == 0 ? 0xA31288 : 0xA312C8);
        mX          = reinterpret_cast<int *>((unknown + m0x3C * 0x10))[(int)m0x40];
        mY          = reinterpret_cast<int *>((0xA31308 + m0x3C * 0x10))[(int)m0x40];
    }

    void AchievementToast::FUN_005d53a8()
    {
        gstd::string key = gstd::string("achievement.") + m0x20;
        m0x2C            = I18n::get(key);
        int titleWidth   = mMinecraftGame->getDefaultFont().getTextWidth(m0x2C, false, 1.f);
        m0x30            = ((mIsKorean ? 112 : 214) - titleWidth) / 2 + 11;

        m0x48 = 0.f;
        m0x54 = 1.f;
        m0x4C = 0.35f;
        m0x50 = 0.35f;
        m0x44 = 1;
        m0x45 = 1;

        m0x24             = I18n::get("achievement.unlocked");
        int subtitleWidth = mMinecraftGame->getDefaultFont().getTextWidth(m0x24, false, 1.f);
        m0x28             = ((mIsKorean ? 112 : 214) - subtitleWidth) / 2 + 11;
    }

    // FUN_0x5D56C0
    // +0x8
    void AchievementToast::tick()
    {
        bool isKorean = Language::getCurrent()->getSubTag() == "ko";

        if (mIsKorean != isKorean)
        {
            mIsKorean = isKorean;
            FUN_005d57f0();
        }
        if (m0x45 == 0 && m0x20.empty() && (&mMinecraftGame->getScreen() == mHudScreen) && mMinecraftGame->getPrimaryLocalPlayer()->m0x1148 == 0)
        {
            GuiData &gui = mMinecraftGame->getGuiData();
            if (gui.getAchievementToastQueueSize())
            {
                m0x20 = gui.dequeAchievementToast();
                FUN_005d53a8();
            }
        }
    }

    // FUN_0x5D58F8
    // +0xC
    void AchievementToast::render(float tick)
    {
        reinterpret_cast<void (*)(AchievementToast *, float)>(0x5D58F8)(this, tick);
    }
}    // namespace MC3DSPluginFramework