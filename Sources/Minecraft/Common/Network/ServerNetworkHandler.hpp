#pragma once

#include "Minecraft/src-deps/Raknet/RakNetTypes.hpp"
#include "NetEventCallback.hpp"

namespace MC3DSPluginFramework
{
    class Player;

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\ServerNetworkHandler.cpp
    class ServerNetworkHandler : public NetEventCallback
    {
    public:
        // FUN_0x3FC3BC
        // +0x0
        void onPlayerReady(Player &player) override {}

        // FUN_0x403B98
        // +0x4
        ~ServerNetworkHandler() override;

        // FUN_0x335F84
        // +0xC
        void onConnect(const NetworkIdentifier &id) override {}

        // FUN_0x335E38
        // +0x10
        void onUnableToConnect() override {}

    private:
        // 0x9BF4B8
    };
}    // namespace MC3DSPluginFramework