#pragma once

#include "../Client/Network/LegacyClientNetworkHandler.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class Level;
    class GameMode;
    class LoopbackPacketSender;
    class NetworkHandler;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\GameSession.cpp"
    class GameSession
    {
    public:
        GameSession(NetworkHandler *networkHandler, gstd::unique_ptr<NetEventCallback> legacyClientNetworkHandler, LoopbackPacketSender *packetSender);
        GameSession(NetworkHandler *networkHandler, gstd::unique_ptr<ServerNetworkHandler> serverNetworkHandler, LoopbackPacketSender *packetSender, gstd::unique_ptr<NetEventCallback> loopback, gstd::unique_ptr<Level> level, gstd::unique_ptr<GameMode> gameMode);
        ~GameSession();

        Level                *getLevel();
        ServerNetworkHandler *getServerNetworkHandler();

        void setLevel(gstd::unique_ptr<Level> level);

        GameMode *getGameMode()
        {
            return mGameMode.get();
        }

    private:
        NetworkHandler                        *mNetworkHandler;    // +0x0
        gstd::unique_ptr<Level>                mLevel;    // +0x4
        gstd::unique_ptr<GameMode>             mGameMode;    // +0x8
        gstd::unique_ptr<ServerNetworkHandler> mServerNetworkHandler;    // +0xC
        gstd::unique_ptr<NetEventCallback>     mLegacyClientNetworkHandler;    // +0x10
        gstd::unique_ptr<NetEventCallback>     mLoopbackCallback;    // +0x14
        LoopbackPacketSender                  *mLoopbackPacketSender;    // +0x18
    };
}    // namespace MC3DSPluginFramework