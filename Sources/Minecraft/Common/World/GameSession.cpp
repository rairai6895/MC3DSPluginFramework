#include "GameSession.hpp"
#include "../Network/LoopbackPacketSender.hpp"
#include "../Network/NetworkHandler.hpp"
#include "Level/Level.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x18F854
    GameSession::GameSession(NetworkHandler *networkHandler, gstd::unique_ptr<NetEventCallback> legacyClientNetworkHandler, LoopbackPacketSender *packetSender) :
        mNetworkHandler(networkHandler),
        mLegacyClientNetworkHandler(std::move(legacyClientNetworkHandler)),
        mLoopbackPacketSender(packetSender)
    {
        ASSERT(mLegacyClientNetworkHandler, "Null legacy client object is not acceptable.");
        mNetworkHandler->setNetEventCallback(mLegacyClientNetworkHandler.get());
    }

    // FUN_0x18F928
    GameSession::GameSession(NetworkHandler *networkHandler, gstd::unique_ptr<ServerNetworkHandler> serverNetworkHandler, LoopbackPacketSender *packetSender, gstd::unique_ptr<NetEventCallback> loopback, gstd::unique_ptr<Level> level, gstd::unique_ptr<GameMode> gameMode) :
        mNetworkHandler(networkHandler),
        mGameMode(std::move(gameMode)),
        mServerNetworkHandler(std::move(serverNetworkHandler)),
        mLoopbackCallback(std::move(loopback)),
        mLoopbackPacketSender(packetSender)
    {
        ASSERT(mServerNetworkHandler, "Null server object is not acceptable.");

        setLevel(std::move(level));

        if (mLoopbackCallback)
            mLoopbackPacketSender->addLoopbackCallback(*mLoopbackCallback);

        mNetworkHandler->setNetEventCallback(mServerNetworkHandler.get());
    }

    // FUN_0x18FADC
    GameSession::~GameSession()
    {
        if (mLoopbackCallback)
            mLoopbackPacketSender->removeLoopbackCallback(*mLoopbackCallback);

        mLoopbackPacketSender->setUserList(nullptr);
        mNetworkHandler->setNetEventCallback(nullptr);
    }

    Level *GameSession::getLevel()
    {
        return mLevel.get();
    }

    ServerNetworkHandler *GameSession::getServerNetworkHandler()
    {
        return mServerNetworkHandler.get();
    }

    // FUN_0x18F788
    void GameSession::setLevel(gstd::unique_ptr<Level> level)
    {
        ASSERT(!mLevel, "This method should only be called once by the one that joins another game.");

        mLevel = std::move(level);
        mLevel->setPacketSender(*mLoopbackPacketSender);
        mLevel->setNetEventCallback(mServerNetworkHandler ? *mServerNetworkHandler : *mLegacyClientNetworkHandler);
        mLoopbackPacketSender->setUserList(&mLevel->getUsers());
        mLevel->setFinishedInitializing();
    }
}    // namespace MC3DSPluginFramework