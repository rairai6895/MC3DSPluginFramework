#include "ClientInstance.hpp"
#include "../Gui/Screens/Screen.hpp"
#include "../Gui/Screens/ScreenChooser.hpp"
#include "../Gui/Screens/ScreenStack.hpp"
#include "../Input/ClientInputHandler.hpp"
#include "../Player/LocalPlayer.hpp"
#include "Minecraft/Common/World/Entity/Entity.hpp"
#include "Minecraft/Common/World/Entity/Player/Abilities.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"
#include "MinecraftGame.hpp"

namespace MC3DSPluginFramework
{

    // FUN_0x251E5C
    // +0x14
    void ClientInstance::onInternetUpdate()
    {
        mMinecraftGame->getScreen().onInternetUpdate();
    }

    // FUN_0x251F3C
    // +0x18
    void ClientInstance::onGameSessionReset()
    {
    }

    MinecraftGame *ClientInstance::getMinecraftGame() const
    {
        return mMinecraftGame;
    }

    Minecraft &ClientInstance::getServerData() const
    {
        return *mServerData;
    }

    // FUN_0x6C72CC
    Entity *ClientInstance::getCameraEntity() const
    {
        return m0x28 ? mPlayer : mLocalPlayer;
    }

    LocalPlayer *ClientInstance::getLocalPlayer() const
    {
        return mLocalPlayer;
    }

    // FUN_0x124DC8
    Level *ClientInstance::getLevel() const
    {
        return mServerData->getLevel();
    }

    // FUN_0x12AAD4
    ClientInputHandler &ClientInstance::getClientInputHandler() const
    {
        return mMinecraftGame->getClientInputHandler();
    }

    // FUN_0x6C13E8
    ScreenChooser &ClientInstance::getScreenChooser() const
    {
        return mMinecraftGame->getScreenChooser();
    }

    // FUN_0x22743C
    ScreenStack &ClientInstance::getScreenStack() const
    {
        return mMinecraftGame->getScreenStack();
    }

    // FUN_0x252474
    Screen &ClientInstance::getScreen() const
    {
        return mMinecraftGame->getScreen();
    }

    // FUN_0x225EBC
    Options &ClientInstance::getOptions() const
    {
        return mMinecraftGame->getOptions();
    }

    // FUN_0x251158
    bool ClientInstance::pushPauseScreen()
    {
        if (isGamePlayActive())
            getScreenChooser().pushPauseScreen();

        return true;
    }

    // isInGame?
    // FUN_0x12AAE4
    bool ClientInstance::FUN_0012aae4() const
    {
        ScreenStack &screenStack = mMinecraftGame->getScreenStack();

        if (!screenStack.empty())
            if (!screenStack.getScreen().isShowingMenu())
                return true;

        return false;
    }

    // FUN_0x6C1130
    bool ClientInstance::isShowingMenu() const
    {
        return mMinecraftGame->isShowingMenu();
    }

    // FUN_0x6C7368
    Font &ClientInstance::getDefaultFont() const
    {
        return mMinecraftGame->getDefaultFont();
    }

    Font &ClientInstance::getSGAFont() const
    {
        return mMinecraftGame->getSGAFont();
    }

    Font &ClientInstance::getSmallFont() const
    {
        return mMinecraftGame->getSmallFont();
    }

    // FUN_0x6C1120
    TextureGroup &ClientInstance::getTextures() const
    {
        return mMinecraftGame->getTextures();
    }

    void ClientInstance::FUN_00251e5c()
    {
        mMinecraftGame->getScreen().onInternetUpdate();
    }

    // FUN_0x6C13D8
    LevelRenderer *ClientInstance::getLevelRenderer() const
    {
        return mMinecraftGame->getLevelRenderer();
    }

    // FUN_0x225EAC
    GuiData &ClientInstance::getGuiData() const
    {
        return mMinecraftGame->getGuiData();
    }

    // FUN_0x3E907C
    void ClientInstance::toggleSpectator()
    {
        Abilities &abilities = mLocalPlayer->getAbilities();
        abilities.setBool(Abilities::NOCLIP, !abilities.getBool(Abilities::NOCLIP));
    }

    // FUN_0x6C15E4
    ResourcePackManager &ClientInstance::getResourcePackManager() const
    {
        return mMinecraftGame->getResourcePackManager();
    }

    // FUN_0x6C13F8
    SkinRepository &ClientInstance::getSkinRepository() const
    {
        return mMinecraftGame->getSkinRepository();
    }

    // FUN_0x3E99DC
    void ClientInstance::pickBlockCreative()
    {
        if (mLocalPlayer->isCreative())
            mLocalPlayer->pickBlockCreative(getLevel()->getHitResult(), false);
    }

    // FUN_0x2520A4
    void ClientInstance::onGameEventNotification(int p1)
    {
        mMinecraftGame->onGameEventNotification(p1);
    }

    // FUN_0x6C734C
    bool ClientInstance::isGamePlayActive() const
    {
        return mMinecraftGame->isGamePlayActive();
    }

    // FUN_0x3E8C98
    bool ClientInstance::handleOpenInventory()
    {
        return reinterpret_cast<bool (*)(ClientInstance *)>(0x3E8C98)(this);
    }

}    // namespace MC3DSPluginFramework