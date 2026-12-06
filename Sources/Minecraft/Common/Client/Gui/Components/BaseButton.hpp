#pragma once

#include "GuiElement.hpp"

namespace MC3DSPluginFramework
{
    class ButtonHandler;

    class BaseButton : public GuiElement
    {
        USE_GAME_ALLOCATOR
    public:
        friend class Hooks;    // バグ修正用

        int getId()
        {
            return mId;
        }

        // ゲーム内関数呼び出ししかしてないコンストラクタ用のデフォルトコンストラクタ
        BaseButton() = default;

        BaseButton(MinecraftGame *minecraftGame, int id, int x, int y, int w, int h, gstd::string localizeKey, bool visualPressOnDrag);
        BaseButton(MinecraftGame *minecraftGame, int id, gstd::string localizeKey, bool visualPressOnDrag);
        BaseButton(MinecraftGame *minecraftGame, int id, int x, int y, gstd::string localizeKey);
        ~BaseButton() override = default;

        void         render(MinecraftGame *minecraftGame, int touchX, int touchY) override;
        bool         pointerPressed(MinecraftGame *minecraftGame, int touchX, int touchY) override;
        bool         pointerReleased(MinecraftGame *minecraftGame, int touchX, int touchY) override;
        void         drawPressed(int p1) override;
        virtual bool clicked(int touchX, int touchY);
        virtual void released();
        virtual void setPressed();
        virtual void setPressed(bool set);
        virtual void Unknown29() = delete;    // +0x90
        virtual void Unknown30() = delete;    // +0x94
        virtual void setMsg();
        virtual u8   getYImage(int p1);
        virtual void renderBackground(MinecraftGame *minecraftGame, int touchX, int touchY);
        virtual void renderFace(int touchX, int touchY);

    protected:
        void init(MinecraftGame *minecraftGame, int id, bool p3, const gstd::string &localizeKey);

        // FUN_0x5E6338
        bool isPressed(int touchX, int touchY)
        {
            if (!mDragging)
                return false;

            return (GuiElement::pointInside(touchX, touchY) || mVisualPressOnDrag);
        }

        void handleLanguageChanged() override;

    public:
        // 0x9CB60C

        char           mUnk1;    // +0x38
        Color          mLabelColor;    // +0x3C
        Color          mPressedLabelColor;    // +0x4C
        Color          mUnk4;    // +0x5C
        gstd::string   mLocalizeKey;    // +0x6C
        gstd::string   mLabel;    // +0x70
        MinecraftGame *mMinecraftGame;    // +0x74
        int            mId;    // +0x78
        bool           mVisualPressOnDrag;    // +0x7C
        bool           mDragging;    // +0x7D
        bool           mUnk8;    // +0x7E
        int            mUnk9;    // +0x80 ラベル表示のモードフラグ
        ButtonHandler *mButtonHandler;    // +0x84
        int            mLabelWidth;    // +0x88
    };
}    // namespace MC3DSPluginFramework