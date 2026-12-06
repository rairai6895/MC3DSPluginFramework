#pragma once

#include "../../Network/NetworkIdentifier.hpp"
#include "../../Network/ServerNetworkHandler.hpp"

namespace MC3DSPluginFramework
{
    class MapInfoRequestPacket;

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\network\\ClientNetworkHandler.cpp
    class ClientNetworkHandler : public ServerNetworkHandler
    {
    public:
        ~ClientNetworkHandler() override;

        // +0x130
        // virtual void handle(const NetworkIdentifier &id, MapInfoRequestPacket &packet) {}

    private:
        // 0x9BDAF4
    };
}    // namespace MC3DSPluginFramework