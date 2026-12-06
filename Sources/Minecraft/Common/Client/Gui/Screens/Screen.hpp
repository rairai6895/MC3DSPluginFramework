#pragma once

#include "../Components/IconButton.hpp"
#include "MenuGamePad.hpp"
#include "Minecraft/Common/Client/Gui/Components/GuiElement.hpp"
#include "Minecraft/Common/Client/Gui/Components/GuiElementContainer.hpp"
#include "Minecraft/Common/Client/Gui/GuiComponent.hpp"
#include "Minecraft/Common/Client/Gui/Screens/BaseScreen.hpp"
#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/Common/Util/Util.hpp"
#include "Minecraft/gstd/gstd_multimap.hpp"
#include "Minecraft/src-deps/3DS/TouchPad.hpp"

namespace MC3DSPluginFramework
{
    class ClientInstance;
    class Font;
    class Button;

    class Screen : public BaseScreen, public GuiComponent, public ButtonHandler
    {
    public:
        Screen(MinecraftGame *minecraftGame, ClientInstance *clientInstance);
        ~Screen() override = default;

        void         _init(int width, int height) override;
        void         setSize(int width, int height) override;
        void         onInternetUpdate() override;
        void         onFocusGained() override;
        void         onFocusLost() override;
        void         terminate() override;
        void         tick() override;
        void         tick(int nTick, int maxTick) override;
        void         updateEvents() override;
        void         render(ScreenContext &ctx) override;
        void         handleInputModeChanged() override;
        void         handleHoloInputModeChanged() override;
        void         handleKeyPress(int p1, int) override;
        void         handleKeyRelease(int p1, int) override;
        bool         handlePointerLocation(void *p1) override;
        void         handlePointerPressed(bool isPressed) override;
        void         handleDirection(int p1, int p2, float x, float y) override;
        bool         handleBackEvent(int p1) override;
        void         handleTextChar(const gstd::string &p1, bool p2, int) override;
        void         handleCaretLocation(int, int) override;
        void         handleLicenseChanged() override;
        void         handleGazeGestureInput(short p1, float p2, float p3, float p4, FocusImpact p5) override;
        void         handleCommandEvent() override;
        bool         renderGameBehind() override;
        bool         absorbsInput() override;
        bool         closeOnPlayerHurt() override;
        int          getWidth() override;
        int          getHeight() override;
        gstd::string getName() override;
        void         toGUICoordinate(int width, int height, int &x, int &y) override;
        virtual void render(int touchX, int touchY, int useScreen, float tick);
        virtual void setupComponents();
        virtual void setupPositions();
        virtual void checkForPointerEvent();
        virtual void controllerEvent();
        virtual void renderBackground(int useScreen);
        virtual Mesh buildDirtBackground(int useScreen);
        virtual void renderDirtBackground(int useScreen);
        virtual void renderBackground(int useScreen, const Mesh &mesh);
        virtual void renderMenuBackground() = delete;    // +0x134
        virtual void confirmResult();
        virtual bool supppressedBySubWindow();
        virtual void onTextBoxUpdated() = delete;    // +0x140
        virtual void handleKeyPress(int p1);
        virtual void handleKeyRelease(int p1);
        virtual void handleTextChar(const gstd::string &p1, bool);
        virtual void handleCaretLocation(int);
        virtual void handlePointerLocation(int touchX, int touchY);
        virtual void handleDirection(int p1, float x, float y);
        virtual bool handleScrollWheel();
        virtual void handleGazeGestureInput(short p1, float p2, float p3, float p4);
        virtual void _buttonClicked(BaseButton &button);
        virtual void renderComponents(int touchX, int touchY, int useScreen, float tick);
        virtual void Unknown91(int touchX, int touchY, int useScreen, float tick);
        virtual void _handlePointerAction(int touchX, int touchY, bool touch);
        virtual void updateComponentSelections();
        virtual void handleButtonDown(BoxedPtr::Shared<GuiButton> button, int touchX, int touchY);
        virtual void handleButtonRelease(BoxedPtr::Shared<GuiButton> button, int touchX, int touchY);
        virtual bool _guiElementClicked();
        virtual void _pointerPressed(int touchX, int touchY);
        virtual void _pointerReleased(int touchX, int touchY);

        // 仮
        enum class InputDevice {
            SlidePad = 1,
            CStick   = 3
        };
        enum class StickDirection {
            Top   = 1,
            Down  = 2,
            Left  = 3,
            Right = 4,
        };

        virtual void _controllerDirectionChanged(InputDevice type, StickDirection dir);
        virtual void _controllerDirectionHeld(InputDevice type, StickDirection dir);
        virtual void onKeyNext();
        virtual void onKeyPrevious();
        virtual void renderButtonTips(bool unknown1, bool unknown2);

    public:
        void _processControllerDirection(int p1)
        {
            reinterpret_cast<void (*)(Screen *, int)>(0x620BB4)(this, p1);
        }

        void FUN_0061f300(int p1)
        {
            mTabButtonIndex = p1;
            mUnk15          = p1;
        }

    protected:
        // 0x9CC9F4

        int                                                 mWidth;    // +0x10
        int                                                 mHeight;    // +0x14
        ClientInstance                                     &mClient;    // +0x18
        gstd::vector<BoxedPtr::Shared<GuiButton>>           mButtons;    // +0x1C
        gstd::vector<BoxedPtr::Shared<GuiButton>>           mUnk2;    // +0x28 ボタンかどうかは分からない
        gstd::vector<BoxedPtr::Shared<GuiButton>>           mTabButtons;    // +0x34
        gstd::vector<BoxedPtr::Shared<GuiElementContainer>> mUnk8;    // +0x40 同じポインタ
        gstd::vector<BoxedPtr::Shared<GuiElementContainer>> mUnk11;    // +0x4C 同じポインタ
        int                                                 mTabButtonIndex;    // +0x58
        int                                                 mUnk15;    // +0x5C
        gstd::unique_ptr<GuiElement>                        mUnk16;    // +0x60 現在のタブ名とか、ButtonTipsの描画に使われてる文字列関係
        Font                                               *mFont;    // +0x64
        BoxedPtr::Shared<GuiButton>                         mDraggingButton;    // +0x68
        bool                                                mPrevTouch;    // +0x70
        gstd::multimap<InputDevice, u32>                    mStickInputs;    // +0x74 Cスティックとスライドパッドの入力が入ってる
    };
}    // namespace MC3DSPluginFramework