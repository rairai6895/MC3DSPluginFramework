#pragma once

#include "Minecraft/Common/Util/BoxedPtr.hpp"
#include "Minecraft/Common/World/Level/BlockPos.hpp"

namespace MC3DSPluginFramework
{
    class Screen;
    class MinecraftGame;
    class ClientInstance;

    class ScreenChooser
    {
        USE_GAME_ALLOCATOR
    public:
        ScreenChooser(MinecraftGame *minecraftGame, ClientInstance *clientInstance, u8 p3);
        ~ScreenChooser() = default;    // FUN_0x23F2E0

        void _pushScreen(BoxedPtr::Shared<Screen> screen);
        void schedulePopScreen(int popCount);

        void pushPauseScreen();
        void pushSystemMessagesScreen();
        void pushOptionsScreen(int p1, int p2);
        void pushSavingScreen(int p1);
        void pushConfirmQuitScreen();
        void pushLeaveLevelScreen();
        void pushStoreItemListScreen();
        void pushContainerCreativeScreen(int startTab);
        void pushContanerInventoryScreen(bool isCreative, const BlockPos &pos, int startTab);
        void pushContanerScreen(const BlockPos &pos, int startTab, bool interactBlock);
        void pushSavingScreen(char p1);
        void pushSdcardLandingScreen(int p1, int p2);

    private:
        MinecraftGame           *mMinecraftGame;    // +0x0
        ClientInstance          *mClientInstance;    // +0x4
        u8                       m0x8;    // +0x8
        BoxedPtr::Shared<void *> m0xC;    // +0xC
    };
}    // namespace MC3DSPluginFramework