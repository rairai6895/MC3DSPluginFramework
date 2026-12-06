#pragma once

#include "RakNetTypes.hpp"

namespace MC3DSPluginFramework::RakNet
{
    enum PluginReceiveResult {
        RR_STOP_PROCESSING_AND_DEALLOCATE = 0,
        RR_CONTINUE_PROCESSING,
        RR_STOP_PROCESSING
    };

    class PluginInterface2
    {
    public:
        PluginInterface2();
        virtual ~PluginInterface2();

        // +0x8
        virtual void OnAttach() {}

        // +0xC
        virtual void OnDetach() {}

        // +0x10
        virtual void Update() {}

        // +0x14
        virtual PluginReceiveResult OnReceive(Packet *packet);

        // +0x18
        virtual void OnRakPeerStartup() {}

        // +0x1C
        virtual void OnRakPeerShutdown() {}

    private:
    };
}    // namespace MC3DSPluginFramework::RakNet