#pragma once

#include "Connector.hpp"
#include "Minecraft/gstd/gstd_vector.hpp"

namespace MC3DSPluginFramework
{
    class UPNPInterface
    {
    public:
        gstd::vector<Connector::ConnectionStateListener *> mConnectionStateListeners;    // +0x0

        char field[988];

    private:
    };
}    // namespace MC3DSPluginFramework