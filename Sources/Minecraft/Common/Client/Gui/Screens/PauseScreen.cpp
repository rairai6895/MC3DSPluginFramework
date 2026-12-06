#include "PauseScreen.hpp"
#include "../Components/NinePatch.hpp"
#include "Minecraft/Common/Client/Game/ClientInstance.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Gui/Screens/ScreenChooser.hpp"
#include "Minecraft/Common/Platform/AppPlatform.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x1A16E8
    void PauseScreen::buildBackground()
    {
        NinePatchFactory builder(mMinecraftGame->getTextures(), *(ResourceLocation *)0xABFD74);

        mBackgroundFrame = builder.createSymmetrical(IntRectangle(56, 160, 8, 8), 2, 2, AppPlatform::BOTTOM_SCREEN_WIDTH, AppPlatform::BOTTOM_SCREEN_HEIGHT);
        mBackground      = builder.createSymmetrical(IntRectangle(80, 176, 8, 8), 3, 3, 308, 204);
    }

    // FUN_0x1A19A8
    PauseScreen::PauseScreen(MinecraftGame *minecraftGame, ClientInstance *clientInstance) :
        Screen(minecraftGame, clientInstance),
        mClosed(false)
    {
    }

    PauseScreen::~PauseScreen() = default;    // FUN_0x1A1A08

    // FUN_0x1A1698
    // +0x78
    bool PauseScreen::handleBackEvent(int p1)
    {
        mMinecraftGame->playSound(Util::hashCode("random.click"), 1, 1);

        if (!mClosed)
        {
            mClosed = 1;
            mMinecraftGame->schedulePopScreen(1);
        }

        return true;
    }

    // FUN_0x6A82E0
    // +0xA0
    bool PauseScreen::renderGameBehind()
    {
        return true;
    }

    // FUN_0x6A82E8
    // +0xF0
    int PauseScreen::getUseScreen()
    {
        return UseScreen::Both;
    }

    // FUN_0x6A82BC
    // +0xF4
    gstd::string PauseScreen::getName()
    {
        return "pause_screen";
    }

    // FUN_0x1A1920
    // +0x110
    void PauseScreen::render(int touchX, int touchY, int useScreen, float tick)
    {
        if (useScreen & UseScreen::Bottom)
        {
            renderBottom();
            Screen::render(touchX, touchY, useScreen, tick);
        }
        if (useScreen & UseScreen::Top)
        {
            renderTop();
        }
    }

    // FUN_0x1A182C
    // +0x114
    void PauseScreen::setupComponents()
    {
        buildBackground();
        setupButtons();
        ResourceLocation &loc = *(ResourceLocation *)0xABFD74;
        mSprite1              = gstd::make_unique<Sprite>(mMinecraftGame, 7, 7, 16, 16, loc, 200, 25, 8, 8);
        mSprite2              = gstd::make_unique<Sprite>(mMinecraftGame, 184, 70, 32, 32, loc, 208, 25, 8, 8);
        Screen::FUN_0061f300(0);
        updateComponentSelections();
    }

    // FUN_0x1A11AC
    // +0x164
    void PauseScreen::_buttonClicked(BaseButton &button)
    {
        mMinecraftGame->playSound(Util::hashCode("random.click") /*0x7E943735*/, 1, 1);
        ScreenChooser &c = mMinecraftGame->getScreenChooser();

        switch (button.getId())
        {
            default: break;
            case 0x2EE:
                if (!mClosed)
                {
                    mClosed = true;
                    c.schedulePopScreen(1);
                }
                break;
            case 0x2EF:
                if (!mClosed)
                {
                    mClosed = true;
                    c.schedulePopScreen(1);
                }
                c.pushSavingScreen(0);
                break;
            case 0x2F0:
                c.pushOptionsScreen(1, 0);
                break;
            case 0x2F1:
                if (!mClosed)
                {
                    mClosed = true;
                    c.schedulePopScreen(1);
                }
                c.pushSavingScreen(1);
                break;
            case 0x2F2:
                c.pushConfirmQuitScreen();
                break;
            case 0x2F3:
            case 0x2F4:
                c.pushLeaveLevelScreen();
                break;
            case 0x2F5:
                c.pushStoreItemListScreen();
                break;
        };
    }

    // FUN_0x1A0C5C
    // +0x1A0
    void PauseScreen::renderBottom()
    {
        mBackgroundFrame->draw(Tessellator::instance, 0, 0);
        mBackground->draw(Tessellator::instance, 6, 30);
        mSprite1->render();
        GuiComponent::drawCenteredString(mFont, I18n::get("pauseScreen.upper"), AppPlatform::BOTTOM_SCREEN_WIDTH / 2, 7, Color::BLACK, false);
    }

    // FUN_0x1A0D68
    // +0x1A4
    void PauseScreen::renderTop()
    {
        GuiComponent::fill(0, 0, AppPlatform::TOP_SCREEN_WIDTH, AppPlatform::TOP_SCREEN_HEIGHT, Color(0, 0, 0, 0.6275));
        GuiComponent::drawCenteredString(mFont, I18n::get("pauseScreen.header"), AppPlatform::TOP_SCREEN_WIDTH / 2, 177, Color::WHITE, false);
        mSprite2->render();
        renderButtonTips(true, true);
    }

    // FUN_0x1A12CC
    void PauseScreen::setupButtons()
    {
        if (mMinecraftGame->getClientInstance().getLevel()->isClientSide())
        {
            appendButton(0x2EE, "pauseScreen.back", 50, 68);
            appendButton(0x2F0, "pauseScreen.options", 50, 100);
            appendButton(0x2F5, "gui.achievements", 50, 132);
            appendButton(0x2F4, "menu.disconnect", 50, 164);
            return;
        }
        if (!mMinecraftGame->m0x253)
        {
            appendButton(0x2EE, "pauseScreen.back", 50, 36);
            appendButton(0x2EF, "pauseScreen.savegame", 50, 68);
            appendButton(0x2F0, "pauseScreen.options", 50, 100);
            appendButton(0x2F5, "gui.achievements", 50, 132);
            appendButton(0x2F1, "pauseScreen.quit", 50, 164);
            appendButton(0x2F2, "pauseScreen.quitnosave", 50, 196);
        }
        else
        {
            appendButton(0x2EE, "pauseScreen.back", 50, 68);
            appendButton(0x2F0, "pauseScreen.options", 50, 100);
            appendButton(0x2F5, "gui.achievements", 50, 132);
            appendButton(0x2F3, "pauseScreen.quitnosave", 50, 164);
        }
    }

    // FUN_0x1A0EA0
    void PauseScreen::appendButton(int id, const gstd::string &localizeKey, int x, int y)
    {
        BoxedPtr::Shared<GuiButton> b(gstd::make_unique<GuiButton>(mMinecraftGame, id, x, y, 220, 29, localizeKey.c_str(), false, INT_MAX));
        b->buildBackground(ResourceLocation("textures/gui/spritesheet", 0), IntRectangle(88, 176, 8, 8), IntRectangle(96, 176, 8, 8), 3, 3, 220, 29);
        mButtons.push_back(b);
        mTabButtons.push_back(b);
    }
}    // namespace MC3DSPluginFramework