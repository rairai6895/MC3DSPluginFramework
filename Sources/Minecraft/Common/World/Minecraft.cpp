#include "Minecraft.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x68105C
    bool Minecraft::isClientSide()
    {
        if (!mGameSession)
            return false;

        Level *level = mGameSession->getLevel();
        return level ? level->isClientSide() : false;
    }

    // FUN_0x681550
    void Minecraft::startClientGame(gstd::unique_ptr<LegacyClientNetworkHandler> legacyClientNetworkHandler)
    {
        mGameSession = gstd::make_unique<GameSession>(mNetworkHandler, std::move(legacyClientNetworkHandler), mLoopbackPacketSender);
    }

    // FUN_0x6817A0
    void Minecraft::onClientCreatedLevel(gstd::unique_ptr<Level> level)
    {
        mGameSession->setLevel(std::move(level));
    }

}    // namespace MC3DSPluginFramework