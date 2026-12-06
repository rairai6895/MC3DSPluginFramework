#pragma once

#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/gstd/gstd_list.hpp"
#include "NetworkIdentifier.hpp"
#include "NetworkPeer.hpp"
#include <functional>

namespace MC3DSPluginFramework
{
    class NetworkPeer;

    class LocalNetworkPeer : public NetworkPeer
    {
    public:
        ~LocalNetworkPeer() override;

        void          sendPacket(const gstd::string &data, Reliability reliability, int compressibility) override;
        DataStatus    receivePacket(gstd::string &outData) override;
        NetworkStatus getNetworkStatus() override;

        void setRemote(LocalNetworkPeer *remote)
        {
            mRemote = remote;
        }

    protected:
        // 0x9B3B54

        LocalNetworkPeer          *mRemote;    // +0x4
        gstd::vector<gstd::string> mPackets;    // +0x8
    };

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\LocalConnector.cpp"
    class LocalConnector
    {
    public:
        class ConnectionCallbacks
        {
        public:
            virtual ~ConnectionCallbacks()                                                                              = default;    // +0x0
            virtual void onNewIncomingLocalConnection(const NetworkIdentifier &id, NetworkPeer *peer)                   = 0;    // +0x8
            virtual void onNewOutgoingLocalConnection(const NetworkIdentifier &id, NetworkPeer *peer)                   = 0;    // +0xC
            virtual void onConnectionClosed(const NetworkIdentifier &id, const gstd::string &message, bool skipMessage) = 0;    // +0x10

        private:
        };

    public:
        // FUN_0x26D378
        void addHost()
        {
            ASSERT(!mHostConnector, "We currently only support a single local host connector.");
            mHostConnector = this;
        }

        LocalNetworkPeer *onNewIncomingConnection(LocalConnector *remote);
        bool              connect();

    private:
        static inline LocalConnector *&mHostConnector = *(LocalConnector **)0xA32594;

        // 0x9AB314

        LocalConnector::ConnectionCallbacks                                        *mCallbacks;    // +0x4
        NetworkIdentifier                                                           mLocalId;    // +0x8
        gstd::list<std::pair<LocalConnector *, gstd::unique_ptr<LocalNetworkPeer>>> mConnections;    // +0x28
        gstd::vector<std::function<void()>>                                         mCallbackQueue;    // +0x40
    };
}    // namespace MC3DSPluginFramework