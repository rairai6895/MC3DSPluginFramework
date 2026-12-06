#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Locale/Language.hpp"
#include "Minecraft/Common/Platform/AppPlatform.hpp"

namespace MC3DSPluginFramework
{

    SystemMessagesScreen::SystemMessagesScreen(MinecraftGame *minecraftGame, ClientInstance *clientInstance) :
        Screen(minecraftGame, clientInstance)
    {
        // reinterpret_cast<void (*)(SystemMessagesScreen *, MinecraftGame *, ClientInstance *, u8)>(0x405F7C)(this, minecraftGame, clientInstance, unknown /* 0固定？*/);
        mMutex.Initialize();

        SystemMessagesScreen *&s_pInstance = *(SystemMessagesScreen **)(0xA31AD4 + 4);

        ASSERT(s_pInstance == nullptr, "Only one system messages screen should be loaded at a time");
        s_pInstance = this;
    }

    // FUN_0x405BCC
    // +0x38
    void SystemMessagesScreen::tick()
    {
        mMutex.Lock();

        for (auto it = mMessages.begin(); it != mMessages.end();)
        {
            it->tick();

            if (it->isTimeUp())
            {
                it = mMessages.erase(it);
                continue;
            }

            ++it;
        }

        mMutex.Unlock();
    }

    // FUN_0x704830
    // +0xA0
    bool SystemMessagesScreen::renderGameBehind()
    {
        return true;
    }

    // FUN_0x70479C
    // +0xA4
    bool SystemMessagesScreen::absorbsInput()
    {
        return false;
    }

    // FUN_0x704840
    // +0xAC
    bool SystemMessagesScreen::isModal()
    {
        return true;
    }

    // FUN_0x704828
    // +0xB0
    bool SystemMessagesScreen::isShowingMenu() const
    {
        return false;
    }

    // FUN_0x704838
    // +0xD4
    bool SystemMessagesScreen::renderOnlyWhenTopMost()
    {
        return false;
    }

    // FUN_0x7047A4
    // +0xF4
    gstd::string SystemMessagesScreen::getName()
    {
        return "system_messages_screen";
    }

    // FUN_0x405D30
    // +0x110
    void SystemMessagesScreen::render(int touchX, int touchY, int useScreen, float tick)
    {
        if (!mMinecraftGame->isShowingScreen("hud_screen"))
            renderMessages(touchX, touchY, useScreen, tick);
    }

    // FUN_0x405BB8
    // +0x114
    void SystemMessagesScreen::setupComponents()
    {
        mWidth = AppPlatform::TOP_SCREEN_WIDTH;
    }

    // FUN_0x405DFC
    void SystemMessagesScreen::renderMessages(int touchX, int touchY, int useScreen, float tick)
    {
        if (mMinecraftGame->isShowingScreen("saving_screen"))
        {
            mMutex.Lock();

            int y = 216;
            for (auto &msg : mMessages)
            {
                int textH = mFont->getTextHeight(msg.mFormatted, mWidth - 2, 0);
                y         = y - textH - 1;
                mFont->drawRaw(msg.mFormatted, 2.f, y, Color::WHITE, 1, 0, 0, 0);
            }

            mMutex.Unlock();
        }
    }

    // FUN_0x11A680
    void SystemMessagesScreen::pushMessage(const gstd::string &msg, bool isKey)
    {
        mMutex.Lock();

        while (mMessages.size() > 2)
            mMessages.pop_back();

        mMessages.insert(mMessages.begin(), Message("", (isKey ? I18n::get(msg, nullptr) : msg), 200, 0));

        mMutex.Unlock();
    }

}    // namespace MC3DSPluginFramework