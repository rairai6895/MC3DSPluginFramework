#include "Minecraft/Common/Client/Gui/Screens/Screen.hpp"
#include "../../Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Game/ClientInstance.hpp"
#include "Minecraft/Common/Client/Gui/Components/GuiElement.hpp"
#include "Minecraft/Common/Client/Renderer/Renderer/ShaderColor.hpp"
#include "Minecraft/src-deps/3DS/TouchPad.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x621078
    Screen::Screen(MinecraftGame *minecraftGame, ClientInstance *clientInstance) :
        BaseScreen(minecraftGame), mClient(*clientInstance)
    {
        reinterpret_cast<Screen *(*)(Screen *, MinecraftGame *, ClientInstance *)>(0x621078)(this, minecraftGame, clientInstance);
    }

    // FUN_0x620D24
    // +0x8
    void Screen::_init(int width, int height)
    {
        reinterpret_cast<void (*)(Screen *, int, int)>(0x620D24)(this, width, height);
    }

    // FUN_0x620F14
    // +0xC
    void Screen::setSize(int width, int height)
    {
        mWidth  = width;
        mHeight = height;

        setupPositions();
    }

    // FUN_0x61FA28
    // +0x18
    void Screen::onInternetUpdate()
    {
        return;
    }

    // FUN_0x61F27C
    // +0x1C
    void Screen::onFocusGained()
    {
        return;
    }

    // FUN_0x61F198
    // +0x20
    void Screen::onFocusLost()
    {
        for (auto &u : mUnk2)
            u->released();
    }

    // FUN_0x621074
    // +0x24
    void Screen::terminate()
    {
        return;
    }

    // FUN_0x620D20
    // +0x38
    void Screen::tick()
    {
        return;
    }

    // FUN_0x620CC8
    // +0x3C
    void Screen::tick(int nTick, int maxTick)
    {
        reinterpret_cast<void (*)(Screen *, int, int)>(0x620CC8)(this, nTick, maxTick);
    }

    // FUN_0x61F24C
    // +0x40
    void Screen::updateEvents()
    {
        checkForPointerEvent();
        controllerEvent();
    }

    // FUN_0x620DDC
    // +0x4C
    void Screen::render(ScreenContext &ctx)
    {
        reinterpret_cast<void (*)(Screen *, ScreenContext &)>(0x620DDC)(this, ctx);
    }

    // FUN_0x620A20
    // +0x58
    void Screen::handleInputModeChanged()
    {
        return;
    }

    // FUN_0x620B30
    // +0x5C
    void Screen::handleHoloInputModeChanged()
    {
        return;
    }

    // FUN_0x61FD10
    // +0x60
    void Screen::handleKeyPress(int p1, int)
    {
        handleKeyPress(p1);
    }

    // FUN_0x620510
    // +0x64
    void Screen::handleKeyRelease(int p1, int)
    {
        handleKeyPress(p1);
    }

    // FUN_0x620830
    // +0x6C
    bool Screen::handlePointerLocation(void *p1)
    {
        handlePointerLocation(*(short *)((u32)p1 + 4), *(short *)((u32)p1 + 6));
        return true;
    }

    // FUN_0x62073C
    // +0x70
    void Screen::handlePointerPressed(bool isPressed)
    {
        TouchPad::setTouch(isPressed);
    }

    // FUN_0x61F69C
    // +0x74
    void Screen::handleDirection(int p1, int p2, float x, float y)
    {
        handleDirection(p1, x, y);
    }

    // FUN_0x61F5C8
    // +0x78
    bool Screen::handleBackEvent(int p1)
    {
        for (auto &element : mUnk8)
            if (element->backPressed(mMinecraftGame, p1))
                return true;

        return false;
    }

    // FUN_0x61F2F4
    // +0x7C
    void Screen::handleTextChar(const gstd::string &p1, bool p2, int)
    {
        handleTextChar(p1, p2);
    }

    // FUN_0x620520
    // +0x80
    void Screen::handleCaretLocation(int p1, int)
    {
        handleCaretLocation(p1);
    }

    // FUN_0x620714
    // +0x88
    void Screen::handleLicenseChanged()
    {
        return;
    }

    // FUN_0x620A14
    // +0x94
    void Screen::handleGazeGestureInput(short p1, float p2, float p3, float p4, FocusImpact p5)
    {
        handleGazeGestureInput(p1, p2, p3, p4);
    }

    // FUN_0x61FD2C
    // +0x9C
    void Screen::handleCommandEvent()
    {
        return;
    }

    // FUN_0x729664
    // +0xA0
    bool Screen::renderGameBehind()
    {
        return reinterpret_cast<bool (*)(Screen *)>(0x729664)(this);
    }

    // FUN_0x729640
    // +0xA4
    bool Screen::absorbsInput()
    {
        return 1;
    }

    // FUN_0x7296B4
    // +0xA8
    bool Screen::closeOnPlayerHurt()
    {
        return false;
    }

    // FUN_0x621064
    // +0xE0
    int Screen::getWidth()
    {
        return mWidth;
    }

    // FUN_0x62106C
    // +0xE4
    int Screen::getHeight()
    {
        return mHeight;
    }

    // FUN_0x729648
    // +0xF4
    gstd::string Screen::getName()
    {
        return "screen";
    }

    // FUN_0x61F6A8
    // +0x108
    void Screen::toGUICoordinate(int width, int height, int &x, int &y)
    {
        x = x * mWidth / width;
        y = y * mHeight / height - 1;
    }

    // FUN_0x620E94
    // +0x110
    void Screen::render(int touchX, int touchY, int useScreen, float tick)
    {
        if (supppressedBySubWindow())
        {
            Unknown91(touchX, touchY, useScreen, tick);
            return;
        }

        renderComponents(touchX, touchY, useScreen, tick);
    }

    // FUN_0x620CC4
    // +0x114
    void Screen::setupComponents()
    {
        return;
    }

    // FUN_0x61F30C
    // +0x118
    void Screen::setupPositions()
    {
        for (auto &u : mUnk8)
            u->Unknown6();
    }

    // FUN_0x62066C
    // +0x11C
    void Screen::checkForPointerEvent()
    {
        if (!mPrevTouch && TouchPad::isTouch())
            _handlePointerAction(TouchPad::getX(), TouchPad::getY(), true);
        else if (mPrevTouch && !TouchPad::isTouch())
            _handlePointerAction(TouchPad::getX(), TouchPad::getY(), false);

        mPrevTouch = TouchPad::isTouch();
    }

    // FUN_0x620B94
    // +0x120
    void Screen::controllerEvent()
    {
        _processControllerDirection(1);
        _processControllerDirection(2);
    }

    // FUN_0x61FA2C
    // +0x124
    void Screen::renderBackground(int useScreen)
    {
        if (!renderGameBehind())
        {
            renderDirtBackground(useScreen);
            return;
        }

        if (useScreen & UseScreen::Top)
            GuiComponent::fill(0, 0, 400, 240, Color(0, 0, 0, 127));
        else
            GuiComponent::fill(0, 0, 320, 240, Color(0, 0, 0, 127));
    }

    // +0x128
    Mesh Screen::buildDirtBackground(int useScreen)
    {
        return reinterpret_cast<Mesh (*)(Screen *, int)>(0x61FE40)(this, useScreen);
    }

    // FUN_0x620744
    // +0x12C
    void Screen::renderDirtBackground(int useScreen)
    {
        renderBackground(useScreen, buildDirtBackground(useScreen));
    }

    // FUN_0x620794
    // +0x130
    void Screen::renderBackground(int useScreen, const Mesh &mesh)
    {
        ShaderColor::currentShaderColor.setColor(Color::WHITE);
        TexturePtr texture(mClient.getTextures(), ResourceLocation("textures/gui/background", 0));
        mesh.render(Materials::ui_texture_and_color, texture, 0, 0);
    }

    // FUN_0x61F278
    // +0x138
    void Screen::confirmResult()
    {
        return;
    }

    // FUN_0x620850
    // +0x13C
    bool Screen::supppressedBySubWindow()
    {
        if (mUnk8.empty())
        {
            for (auto &b : mButtons)
                if (b->suppressOtherGUI())
                    return true;

            return false;
        }

        for (auto &u : mUnk8)
            if (u->suppressOtherGUI())
                break;

        return true;
    }

    // FUN_0x61FD0C
    // +0x144
    void Screen::handleKeyPress(int p1)
    {
        return;
    }

    // ボタン入力
    // FUN_0x61FFD4
    // +0x148
    void Screen::handleKeyRelease(int p1)
    {
        reinterpret_cast<void (*)(Screen *, int)>(0x61FFD4)(this, p1);
    }

    // FUN_0x61F284
    // +0x14C
    void Screen::handleTextChar(const gstd::string &p1, bool p2)
    {
        for (auto &data : mUnk8)
        {
            if (data->suppressOtherGUI())
                data->handleTextChar(mMinecraftGame, p1, p2);
        }
    }

    // FUN_0x62051C
    // +0x150
    void Screen::handleCaretLocation(int)
    {
        return;
    }

    // FUN_0x19C05C
    // +0x154
    void Screen::handlePointerLocation(int touchX, int touchY)
    {
        TouchPad::setX(touchX);
        TouchPad::setY(touchY);
    }

    // FUN_0x61F62C
    // +0x158
    void Screen::handleDirection(int directionId /*0:スライドパッド, 3:Cスティック*/, float x, float y)
    {
        if (directionId == 2)
        {
            handleScrollWheel();
            return;
        }

        int stickId;

        if (directionId < 2)
        {
            stickId = 1;
        }
        else
        {
            if (directionId != 3)
                return;

            stickId = 0;
        }

        stickId += directionId;
        MenuGamePad::setX(stickId, x);
        MenuGamePad::setY(stickId, y);
    }

    // FUN_0x61FD1C
    // +0x15C
    bool Screen::handleScrollWheel()
    {
        return 0;
    }

    // FUN_0x620A10
    // +0x160
    void Screen::handleGazeGestureInput(short p1, float p2, float p3, float p4)
    {
        return;
    }

    // FUN_0x61F280
    // +0x164
    void Screen::_buttonClicked(BaseButton &button)
    {
        return;
    }

    // FUN_0x61ECD0
    // +0x168
    void Screen::renderComponents(int touchX, int touchY, int useScreen, float tick)
    {
        for (auto &u : mUnk8)
            u->render(mMinecraftGame, touchX, touchY);

        for (auto &b : mButtons)
            if (!b->mUnk8)
                b->render(mMinecraftGame, touchX, touchY);
    }

    // FUN_0x61FB14
    // +0x16C
    void Screen::Unknown91(int touchX, int touchY, int useScreen, float tick)
    {
        for (auto &u : mUnk8)
        {
            u->Unknown5(mMinecraftGame, touchX, touchY);
        }

        for (auto &b : mButtons)
        {
            b->Unknown5(mMinecraftGame, touchX, touchY);
        }
    }

    // FUN_0x6205E8
    // +0x170
    void Screen::_handlePointerAction(int touchX, int touchY, bool touch)
    {
        int x = mWidth * touchX / 320;
        int y = mHeight * touchY / 240;

        if (touch)
            _pointerPressed(x, y - 1);
        else
            _pointerReleased(x, y - 1);
    }

    // FUN_0x620A84
    // +0x174
    void Screen::updateComponentSelections()
    {
        for (int i = 0; i < mUnk11.size(); ++i)
            mUnk11[i]->setSelected(mUnk15 == i);

        for (int i = 0; i < mTabButtons.size(); ++i)
            mTabButtons[i]->setSelected(mTabButtonIndex == i);
    }

    // FUN_0x61FC74
    // +0x178
    void Screen::handleButtonDown(BoxedPtr::Shared<GuiButton> button, int touchX, int touchY)
    {
        if (!button->isActive())
            return;

        if (!button->clicked(touchX, touchY))
            return;

        button->pointerPressed(mMinecraftGame, touchX, touchY);
        button->setPressed(true);
        mDraggingButton = button;
    }

    // FUN_0x61FD30
    // +0x17C
    void Screen::handleButtonRelease(BoxedPtr::Shared<GuiButton> button, int touchX, int touchY)
    {
        if (mDraggingButton != button)
            return;

        if (!button->clicked(touchX, touchY))
            return;

        _buttonClicked(*button);
    }

    // FUN_0x61FD24
    // +0x180
    bool Screen::_guiElementClicked()
    {
        return 0;
    }

    // FUN_0x61F34C
    // +0x184
    void Screen::_pointerPressed(int touchX, int touchY)
    {
        if (!supppressedBySubWindow())
        {
            for (auto &u : mUnk8)
                if (u->pointerPressed(mMinecraftGame, touchX, touchY))
                    return;

            for (auto &b : mButtons)
                handleButtonDown(b, touchX, touchY);
        }
        else
        {
            for (auto &b : mButtons)
                if (b->suppressOtherGUI())
                    b->focusedMouseClicked(mMinecraftGame, touchX, touchY);

            for (auto &u : mUnk8)
                if (u->suppressOtherGUI())
                    u->focusedMouseClicked(mMinecraftGame, touchX, touchY);
        }
    }

    // FUN_0x61F6F8
    // +0x188
    void Screen::_pointerReleased(int touchX, int touchY)
    {
        reinterpret_cast<void (*)(Screen *, int, int)>(0x61F6F8)(this, touchX, touchY);
    }

    // FUN_0x620B34
    // +0x18C
    void Screen::_controllerDirectionChanged(InputDevice type, StickDirection dir)
    {
        if (type != InputDevice::SlidePad)
            return;

        if (dir == StickDirection::Top)
            onKeyPrevious();
        else if (dir == StickDirection::Down)
            onKeyNext();

        updateComponentSelections();
    }

    // FUN_0x620A24
    // +0x190
    void Screen::_controllerDirectionHeld(InputDevice type, StickDirection dir)
    {
        Screen::_controllerDirectionChanged(type, dir);    // 同じコードだからそのまま呼び出し
    }

    // FUN_0x620F28
    // +0x194
    void Screen::onKeyNext()
    {
        if (mUnk11.empty() && mTabButtons.empty())
            return;

        mMinecraftGame->playSound(Util::hashCode("random.click") /*0x7E943735*/, 1, 1);

        if (mUnk11.size() == ++mUnk15)
            mUnk15 = 0;

        if (mTabButtons.size() == ++mTabButtonIndex)
            mTabButtonIndex = 0;
    }

    // FUN_0x620FC4
    // +0x198
    void Screen::onKeyPrevious()
    {
        if (mUnk11.empty() && mTabButtons.empty())
            return;

        mMinecraftGame->playSound(Util::hashCode("random.click") /*0x7E943735*/, 1, 1);

        if (mUnk15-- == 0)
            mUnk15 = mUnk11.size() - 1;

        if (mTabButtonIndex-- == 0)
            mTabButtonIndex = mTabButtons.size() - 1;
    }

    // FUN_0x61EE5C
    // +0x19C
    void Screen::renderButtonTips(bool unknown1, bool unknown2)
    {
        reinterpret_cast<void (*)(Screen *, bool, bool)>(0x61EE5C)(this, unknown1, unknown2);
    }

}    // namespace MC3DSPluginFramework