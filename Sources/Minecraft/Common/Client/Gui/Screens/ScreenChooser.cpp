#include "Minecraft/Common/Client/Gui/Screens/ScreenChooser.hpp"
#include "Minecraft/Common/Client/Game/ClientInstance.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Gui/Screens/PauseScreen.hpp"
#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x23F2B4
    ScreenChooser::ScreenChooser(MinecraftGame *minecraftGame, ClientInstance *clientInstance, u8 p3) :
        mMinecraftGame(minecraftGame),
        mClientInstance(clientInstance),
        m0x8(p3)
    {
    }

    // FUN_0x23AC6C
    void ScreenChooser::_pushScreen(BoxedPtr::Shared<Screen> screen)
    {
        mMinecraftGame->pushScreen(screen);
    }

    // FUN_0x23C55C
    void ScreenChooser::schedulePopScreen(int popCount)
    {
        mMinecraftGame->schedulePopScreen(popCount);
    }

    // FUN_0x23B758
    void ScreenChooser::pushPauseScreen()
    {
        _pushScreen(gstd::make_unique<PauseScreen>(mMinecraftGame, mClientInstance));
    }

    // FUN_0x23E50C
    void ScreenChooser::pushSystemMessagesScreen()
    {
        _pushScreen(gstd::make_unique<SystemMessagesScreen>(mMinecraftGame, mClientInstance));
    }

    void ScreenChooser::pushOptionsScreen(int p1, int p2)
    {
        reinterpret_cast<void (*)(ScreenChooser *, int, int)>(0x23C430)(this, p1, p2);
    }

    void ScreenChooser::pushSavingScreen(int p1)
    {
        reinterpret_cast<void (*)(ScreenChooser *, int)>(0x23BA6C)(this, p1);
    }

    void ScreenChooser::pushConfirmQuitScreen()
    {
        reinterpret_cast<void (*)(ScreenChooser *)>(0x23E610)(this);
    }

    void ScreenChooser::pushLeaveLevelScreen()
    {
        reinterpret_cast<void (*)(ScreenChooser *)>(0x23D5D4)(this);
    }

    void ScreenChooser::pushStoreItemListScreen()
    {
        reinterpret_cast<void (*)(ScreenChooser *)>(0x23DA40)(this);
    }

    void ScreenChooser::pushContainerCreativeScreen(int startTab)
    {
        reinterpret_cast<void (*)(ScreenChooser *, int)>(0x23EB38)(this, startTab);
    }

    void ScreenChooser::pushContanerInventoryScreen(bool isCreative, const BlockPos &pos, int startTab)
    {
        reinterpret_cast<void (*)(ScreenChooser *, bool, const BlockPos &, int)>(0x23DE64)(this, isCreative, pos, startTab);
    }

    void ScreenChooser::pushContanerScreen(const BlockPos &pos, int startTab, bool interactBlock)
    {
        reinterpret_cast<void (*)(ScreenChooser *, const BlockPos &pos, int startTab, bool interactBlock)>(0x23C660)(this, pos, startTab, interactBlock);
    }

    void ScreenChooser::pushSavingScreen(char p1)
    {
        reinterpret_cast<void (*)(ScreenChooser *, char)>(0x23BA6C)(this, p1);
    }

    void ScreenChooser::pushSdcardLandingScreen(int p1, int p2)
    {
        reinterpret_cast<void (*)(ScreenChooser *, int, int)>(0x23E08C)(this, p1, p2);
    }

}    // namespace MC3DSPluginFramework