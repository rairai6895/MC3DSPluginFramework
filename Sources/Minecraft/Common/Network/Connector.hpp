#pragma once

#include "Minecraft/src-deps/Raknet/RakNetTypes.hpp"

namespace MC3DSPluginFramework
{
    class Connector
    {
    public:
        struct NatPunchInfo
        {
            bool                  isValid;    // +0x0
            bool                  addressIsDirty;    // +0x1
            bool                  succeeded;    // +0x2
            RakNet::SystemAddress externalAddress;    // +0x4
            RakNet::TimeMS        startPingSentTime;    // +0x0
            RakNet::TimeMS        pingSentTime;
            RakNet::TimeMS        startPongReceivedTime;
            RakNet::TimeMS        pongReceivedTime;
        };

        class ConnectionStateListener
        {
        };

    private:
    };
}    // namespace MC3DSPluginFramework