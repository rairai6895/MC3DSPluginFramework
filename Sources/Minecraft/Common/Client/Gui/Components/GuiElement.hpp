#pragma once

#include "../GuiComponent.hpp"
#include "Minecraft/src-deps/Core/Math/Color.hpp"

namespace MC3DSPluginFramework
{
    class NinePatchLayer;
    class MinecraftGame;

    // 仮名
    class ILocalizable
    {
    public:
        ILocalizable()
        {
            reinterpret_cast<ILocalizable *(*)(ILocalizable *)>(0x26DAC8)(this);
        }

        virtual ~ILocalizable()
        {
            reinterpret_cast<void (*)(ILocalizable *)>(0x26DC20)(this);
        }

        // FUN_0x26DAC4
        virtual void handleLanguageChanged()
        {
            return;
        }

    private:
    };

    class GuiElement : public GuiComponent, public ILocalizable
    {
        USE_GAME_ALLOCATOR
    public:
        // ゲーム内関数呼び出ししかしてないコンストラクタ用のデフォルトコンストラクタ
        GuiElement() = default;

        GuiElement(bool active, bool visible, int x, int y, int w, int h, int useScreen);
        ~GuiElement() override;

        virtual void setSize(int w, int h);
        virtual void setX(int x);
        virtual void setY(int y);
        virtual void Unknown2() {};    // +0x14
        virtual void Unknown3(MinecraftGame *minecraftGame);
        virtual void render(MinecraftGame *minecraftGame, int touchX, int touchY);
        virtual void Unknown5(MinecraftGame *minecraftGame, int touchX, int touchY);
        virtual void Unknown6();
        virtual bool pointerPressed(MinecraftGame *minecraftGame, int touchX, int touchY);
        virtual bool pointerReleased(MinecraftGame *minecraftGame, int touchX, int touchY);
        virtual void focusedMouseClicked(MinecraftGame *minecraftGame, int touchX, int touchY);
        virtual void focusedMouseReleased(MinecraftGame *minecraftGame, int x, int y);
        virtual void handleButtonPress() = delete;    // +0x38
        virtual void handleButtonRelease(MinecraftGame *minecraftGame, int p2);
        virtual void handleTextChar(MinecraftGame *minecraftGame, const gstd::string &p1, bool p2);
        virtual void handleCaretLocation() = delete;    // +0x44
        virtual bool backPressed(MinecraftGame *minecraftGame, int p2);
        virtual void setKeyboardHeight() = delete;    // +0x4C
        virtual bool pointInside(int x, int y);
        virtual bool suppressOtherGUI();
        virtual void setTextboxText() = delete;    // +0x58
        virtual bool hasFocus();
        virtual void setFocus()                      = delete;    // +0x60
        virtual void handleControllerDirectionHeld() = delete;    // +0x64
        virtual int  getHeight();
        virtual void drawSelected(int offset);
        virtual void drawPressed(int p1) {}    // +0x70
        virtual void drawSliderSelected();
        virtual void onSelectedChanged();
        virtual bool hasChildren();

    public:
        // FUN_0x1524B8
        void setSelected(bool set)
        {
            bool prevSelected = mSelected;
            mSelected         = set;

            if (prevSelected != set)
                onSelectedChanged();
        }

        bool isActive() { return mActive; }
        bool isVisible() { return mVisible; }

    protected:
        // 0x996958
    public:
        bool mActive;    // +0x8

    protected:
        bool mVisible;    // +0x9

    public:
        int mX;    // +0xC
        int mY;    // +0x10
        int mWidth;    // +0x14
        int mHeight;    // +0x18

    protected:
        Color                            mBackgroundColor;    // +0x1C
        gstd::unique_ptr<NinePatchLayer> mUnk2;    // +0x2C
        bool                             mSelected;    // +0x30
        bool                             mUnk3;    // +0x31
        int                              mUseScreen;    // +0x34
    };
}    // namespace MC3DSPluginFramework