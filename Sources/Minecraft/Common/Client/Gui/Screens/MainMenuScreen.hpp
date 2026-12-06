#pragma once

#include "Screen.hpp"

namespace MC3DSPluginFramework
{
    class SkinRenderer;
    class CubemapBackgroundScreen;

    class MainMenuScreen : public Screen
    {
        USE_GAME_ALLOCATOR
    public:
        MainMenuScreen(MinecraftGame *minecraftGame, ClientInstance *clientInstance, CubemapBackgroundScreen *cubemapBackgroundScreen);
        ~MainMenuScreen() override;

        void         tick() override;
        bool         handleBackEvent(int p1) override;
        int          getUseScreen() override;
        gstd::string getName() override;
        void         render(int touchX, int touchY, int useScreen, float tick) override;
        void         setupComponents() override;
        void         setupPositions() override;
        void         handleKeyRelease(int p1) override;
        void         _buttonClicked(BaseButton &button) override;

    public:
        void _setupPatchPopup();

    private:
        // FUN_0x5E68DC
        gstd::string getVersionString()
        {
            return "v1.1.7";
        }

    private:
        // 0x9AB390

        gstd::unique_ptr<SkinRenderer>   mSkinRenderer;    // +0x90
        CubemapBackgroundScreen         *mCubemapBackgroundScreen;    // +0x94
        gstd::unique_ptr<NinePatchLayer> mPopUpBackground;    // +0x98
        gstd::string                     mPopUp;    // +0x9C
        gstd::string                     mPopUpDesc;    // +0xA0
        bool                             mDrawPopUp;    // +0xA4
        bool                             m0xA5;    // +0xA5
        float                            mPopUpWidth;    // +0xA8
        float                            mPopUpHeight;    // +0xAC
        float                            m0xB0;    // +0xB0
        float                            m0xB4;    // +0xB4
        float                            m0xB8;    // +0xB8
        float                            m0xBC;    // +0xBC
        gstd::string                     mCopyright;    // +0xC0
        float                            mCopyrightDrawX;    // +0xC4
        gstd::string                     mVersion;    // +0xC8 v1.1.7 Optionsのフラグで描画される
        float                            mVersionDrawX;    // +0xCC
        short                            m0xD0;    // +0xD0
        short                            m0xD2;    // +0xD2
    };
}    // namespace MC3DSPluginFramework