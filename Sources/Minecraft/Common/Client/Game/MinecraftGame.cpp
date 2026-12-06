#include "MinecraftGame.hpp"
#include "ClientInstance.hpp"
#include "Minecraft/Common/Client/Gui/Screens/ScreenChooser.hpp"
#include "Minecraft/Common/Client/Gui/Screens/ScreenStack.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"
#include "Minecraft/Common/Client/Social/Multiplayer.hpp"
#include "Minecraft/Common/Client/Sound/SoundEngine.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"

namespace MC3DSPluginFramework
{
    void MinecraftGame::onAppResumed()
    {
        reinterpret_cast<void (*)(MinecraftGame *)>(0x2269D4)(this);
    }

    void MinecraftGame::_setupLevelRendering(Level *level, LocalPlayer *player)
    {
        reinterpret_cast<void (*)(MinecraftGame *, Level *, LocalPlayer *)>(0x22AD74)(this, level, player);
    }

    void MinecraftGame::pushScreen(BoxedPtr::Shared<Screen> newScreen)
    {
        reinterpret_cast<void (*)(MinecraftGame *, BoxedPtr::Shared<Screen>)>(0x226054)(this, newScreen);
    }

    bool MinecraftGame::isShowingScreen(gstd::string screen) const
    {
        return reinterpret_cast<bool (*)(const MinecraftGame *, gstd::string)>(0x6C12B8)(this, screen);
    }

    ScreenStack &MinecraftGame::getScreenStack() const
    {
        return *mScreenStack;
    }

    gstd::vector<gstd::unique_ptr<ClientInstance>> &MinecraftGame::getClientInstances()
    {
        return mClientInstances;
    }

    // FUN_0x22BF04
    ClientInstance &MinecraftGame::getClientInstance() const
    {
        return *mClientInstances[0];
    }

    // FUN_0x25118C
    LocalPlayer *MinecraftGame::getPrimaryLocalPlayer()
    {
        return getClientInstance().getLocalPlayer();
    }

    // FUN_0x6C1400
    SkinRepository &MinecraftGame::getSkinRepository() const
    {
        ASSERT(mSkinRepository != nullptr, "The skin repository has not be created yet.");
        return *mSkinRepository;
    }

    // FUN_0x6C16B4
    ResourcePackRepository &MinecraftGame::getResourcePackRepository() const
    {
        ASSERT(mResourcePackRepository != nullptr, "The resource pack repository has not be created yet.");
        return *mResourcePackRepository;
    }

    // FUN_0x6C15EC
    ResourcePackManager &MinecraftGame::getResourcePackManager() const
    {
        ASSERT(mResourcePackManager != nullptr, "The resource pack manager has not be created yet.");
        return *mResourcePackManager;
    }

    // FUN_0x6C1330
    GeometryGroup &MinecraftGame::getGeometryGroup() const
    {
        ASSERT(mGeometryGroup != nullptr, "The model repository has not be created yet.");
        return *mGeometryGroup;
    }

    // FUN_0x6C14CC
    SkinGeometryGroup &MinecraftGame::getSkinGeometryGroup() const
    {
        ASSERT(mSkinGeometryGroup != nullptr, "The skin model repository has not be created yet.");
        return *mSkinGeometryGroup;
    }

    // FUN_0x6C1220
    UserManager &MinecraftGame::getUserManager() const
    {
        ASSERT(mUserManager != nullptr, "UserManager must have been created here.");
        return *mUserManager;
    }

    // FUN_0x6C1178
    Social::Multiplayer &MinecraftGame::getMultiPlayer() const
    {
        ASSERT(mMultiplayer != nullptr, "Multiplayer must have been created here.");
        return *mMultiplayer;
    }

    ScreenChooser &MinecraftGame::getScreenChooser() const
    {
        return *mScreenChooser;
    }

    // FUN_0x12D544
    Screen &MinecraftGame::getScreen() const
    {
        return mScreenStack->getScreen();
    }

    // FUN_0x6AB384
    BoxedPtr::Shared<Screen> MinecraftGame::getScreenByName(const gstd::string &name) const
    {
        return mScreenStack->getScreenByName(name);
    }

    Font &MinecraftGame::getDefaultFont() const
    {
        return *mDefaultFont;
    }

    Font &MinecraftGame::getSGAFont() const
    {
        return *mSGAFont;
    }

    Font &MinecraftGame::getSmallFont() const
    {
        return *mSmallFont;
    }

    ClientInputHandler &MinecraftGame::getClientInputHandler() const
    {
        return *mClientInputHandler;
    }

    // FUN_0x225EC4
    Options &MinecraftGame::getOptions() const
    {
        return *mUserManager->getOptions()->second;
    }

    // FUN_0x1A82FC
    void MinecraftGame::schedulePopScreen(int popCount)
    {
        mScreenStack->schedulePopScreen(popCount);
    }

    TextureGroup &MinecraftGame::getTextures() const
    {
        return *mTextures;
    }

    LevelRenderer *MinecraftGame::getLevelRenderer() const
    {
        return mLevelRenderer.get();
    }

    // FUN_0x230B18
    void MinecraftGame::playSound(u32 hashId, float volume, float pitch)
    {
        mSoundEngine->play(hashId, volume, pitch);
    }

    // FUN_0x225EAC
    GuiData &MinecraftGame::getGuiData() const
    {
        return *mGuiData;
    }

    // virtual
    // FUN_0x251144
    Minecraft &MinecraftGame::getServerData() const
    {
        return getClientInstance().getServerData();
    }

    // FUN_0x1A8BB8
    void MinecraftGame::onGameEventNotification(int p1)
    {
        mScreenStack->onGameEventNotification(p1);
    }

    bool MinecraftGame::isShowingMenu() const
    {
        return getScreenStack().getScreen().isShowingMenu();
    }

    // FUN_0x6AB228
    bool MinecraftGame::isGamePlayActive() const
    {
        return getScreenStack().isGamePlayActive();
    }

    SystemMessages &MinecraftGame::getSystemMessages()
    {
        return mSystemMessages;
    }

    // FUN_0x22AFBC
    bool MinecraftGame::onClientCreatedLevel(gstd::unique_ptr<Level> level, gstd::unique_ptr<LocalPlayer> player)
    {
        level->addPlayer(std::move(player));
        getServerData().onClientCreatedLevel(std::move(level));
        mMultiplayer->onEnterLevel(getServerData().getLevel());

        return true;
    }

}    // namespace MC3DSPluginFramework