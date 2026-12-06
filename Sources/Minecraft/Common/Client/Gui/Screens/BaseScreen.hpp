#pragma once

#include "../Components/BaseButton.hpp"
#include "Minecraft/Common/Client/Gui/GuiComponent.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class MinecraftGame;
    class BaseButton;

    class RenderGraphContext;
    class ScreenContext;

    class FocusImpact
    {
    };

    // 3本目のvtable
    class ButtonHandler
    {
    public:
        virtual ~ButtonHandler() = default;

        virtual void _buttonClicked(BaseButton &button)
        {
            return;
        }

    private:
    };

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\gui\\screens\\BaseScreen.cpp"
    // Screen系の基盤関数を持ってる
    // 1本目のvtable
    class BaseScreen
    {
    public:
        // FUN_0x14EAD0
        BaseScreen(MinecraftGame *minecraftGame)
        {
            //*(u32 *)this   = 0x994E8C;
            mMinecraftGame = minecraftGame;
        }

    public:
        virtual ~BaseScreen() = default;    // +0x0
        // deletingDestructor +0x4

        virtual void _init(int width, int height);    // +0x8
        virtual void setSize(int width, int height);    // +0xC
        virtual void onSetKeyboardHeight()   = delete;    // +0x10
        virtual void setAssociatedBlockPos() = delete;    // +0x14
        virtual void onInternetUpdate();    // +0x18
        virtual void onFocusGained();    // +0x1C
        virtual void onFocusLost();    // +0x20
        virtual void terminate();    // +0x24

        // +0x28
        virtual void onGameEventNotification(int p1)
        {
            return;
        }

        // +0x2C
        virtual void _handleDirtyVisualTree()
        {
            return;
        }

        virtual void Unknown11() = delete;    // +0x30
        virtual void Unknown12() = delete;    // +0x34
        virtual void tick()      = 0;    // +0x38

        // +0x3C
        virtual void tick(int nTick, int maxTick)
        {
            return;
        }

        virtual void updateEvents();    // +0x40

        // +0x44
        virtual void applyInput(float p1)
        {
            return;
        }

        // +0x48
        virtual void preRenderUpdate(RenderGraphContext &)
        {
            return;
        }

        virtual void render(ScreenContext &ctx);    // +0x4C

        // +0x50
        virtual void postRenderUpdate()
        {
            return;
        }

        virtual void setupAndRender() = delete;    // +0x54

        virtual void handleInputModeChanged();    // +0x58
        virtual void handleHoloInputModeChanged();    // +0x5C
        virtual void handleKeyPress(int p1, int);    // +0x60
        virtual void handleKeyRelease(int p1, int);    // +0x64

        virtual void handleRawInputEvent() = delete;    // +0x68

        virtual bool handlePointerLocation(void *p1);    // +0x6C
        virtual void handlePointerPressed(bool isPressed);    // +0x70
        virtual void handleDirection(int p1, int p2, float x, float y);    // +0x74

        virtual bool handleBackEvent(int p1);    // +0x78

        virtual void handleTextChar(const gstd::string &p1, bool p2, int);    // +0x7C
        virtual void handleCaretLocation(int p1, int);    // +0x80

        virtual void setTextboxText() = delete;    // +0x84

        virtual void handleLicenseChanged();    // +0x88
        virtual void handleIdentityGained() = delete;    // +0x8C
        virtual void handleIdentityLost()   = delete;    // +0x90
        virtual void handleGazeGestureInput(short p1, float p2, float p3, float p4, FocusImpact p5);    // +0x94

        // +0x98
        virtual void handleDictationEvent()
        {
            return;
        }

        virtual void handleCommandEvent();    // +0x9C
        virtual bool renderGameBehind();    // +0xA0
        virtual bool absorbsInput();    // +0xA4
        virtual bool closeOnPlayerHurt();    // +0xA8

        // +0xAC
        virtual bool isModal()
        {
            return false;
        }

        // +0xB0
        virtual bool isShowingMenu() const
        {
            return true;
        }

        // +0xB4
        virtual bool shouldStealMouse()
        {
            return 0;
        }

        // +0xB8
        virtual bool Unknown46()
        {
            return 0;
        }

        // +0xBC
        virtual bool isOverlay()
        {
            return false;
        }

        virtual void screenDrawsLast()   = delete;    // +0xC0
        virtual void getFocusedControl() = delete;    // +0xC4
        virtual void isWorldViewer()     = delete;    // +0xC8

        // +0xCC
        virtual bool isPauseScreen()
        {
            return 0;
        }

        // +0xD0
        virtual bool isPlayScreen() const
        {
            return !isShowingMenu();
        }

        // +0xD4
        virtual bool renderOnlyWhenTopMost()
        {
            return true;
        }

        virtual void lowFreqRendering() = delete;    // +0xD8

        // +0xDC
        virtual bool ignoreAsTop()
        {
            return 0;
        }

        virtual int getWidth();    // +0xE0
        virtual int getHeight();    // +0xE4

        virtual void getRenderingAABB()        = delete;    // +0xE8
        virtual void getNumberOfRenderPasses() = delete;    // +0xEC

        // getEyeRenderingMode
        // +0xF0
        virtual int getUseScreen()
        {
            return UseScreen::Both;
        }

        // +0xF4
        virtual gstd::string getName()
        {
            return "base_screen";
        }

        virtual void getScreenNameW()     = delete;    // +0xF8
        virtual void getSendEvents()      = delete;    // +0xFC
        virtual void getEventProperties() = delete;    // +0x100

        // +0x104
        virtual void processBufferedTextCharEvents()
        {
            return;
        }

        // +0x108
        virtual void toGUICoordinate(int screenWidth, int screenHeight, int &x, int &y)
        {
            return;
        }

        // +0x10C
        virtual void _setupScreen(u32 unknown)
        {
            reinterpret_cast<void (*)(BaseScreen *, u32)>(0x14E694)(this, unknown);
        }

    protected:
        MinecraftGame *mMinecraftGame;
    };

}    // namespace MC3DSPluginFramework