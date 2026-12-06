#pragma once

namespace MC3DSPluginFramework
{
    class Player;
    class NetworkIdentifier;

    class NetEventCallback
    {
    public:
        // +0x0
        virtual void onPlayerReady(Player &player) = 0;

        // +0x4
        virtual ~NetEventCallback() = default;

        // +0xC
        virtual void onConnect(const NetworkIdentifier &id) = 0;

        // +0x10
        virtual void onUnableToConnect() = 0;

    private:
    };
}    // namespace MC3DSPluginFramework