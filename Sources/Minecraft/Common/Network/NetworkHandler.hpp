#pragma once

#include "LocalConnector.hpp"
#include "Minecraft/gstd/gstd_chrono.hpp"
#include "NetworkIdentifier.hpp"
#include "RakNetInstance.hpp"

namespace MC3DSPluginFramework
{
    class Packet;
    class ServerNetworkHandler;
    class NetworkStatistics;
    class NetworkPeer;
    class UPNPInterface;
    class RakNetServerLocator;
    class NetEventCallback;

    class INetworkHandler
    {
    public:
        virtual ~INetworkHandler() = default;    // +0x0

        virtual void onNewIncomingConnection(const NetworkIdentifier &id, NetworkPeer *peer)                        = 0;    // +0x8
        virtual void onNewOutgoingConnection(const NetworkIdentifier &id, NetworkPeer *peer)                        = 0;    // +0xC
        virtual void onConnectionClosed(const NetworkIdentifier &id, const gstd::string &message, bool skipMessage) = 0;    // +0x10
        virtual void onUnableToConnect()                                                                            = 0;    // +0x14

        virtual void vFunc0x18() = delete;
        virtual void vFunc0x1C() = delete;
        virtual void vFunc0x20() = delete;
        virtual void vFunc0x24() = delete;
        virtual void vFunc0x28() = delete;
        virtual void vFunc0x2C() = delete;

    private:
    };

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\NetworkHandler.cpp"
    class NetworkHandler : public INetworkHandler, public RakPeerHelper::IPSupportInterface, public LocalConnector::ConnectionCallbacks
    {
    public:
        struct Connection
        {
            // maybe
            enum class Type : char {
                Remote,
                Local,
            };

            NetworkIdentifier                      mId;    // +0x0
            Type                                   m0x20;    // +0x20 Type?
            gstd::unique_ptr<unknown_t<>>          m0x24;    // +0x24
            gstd::unique_ptr<unknown_t<>>          mEncryptedNetworkPeer;    // +0x28
            gstd::unique_ptr<unknown_t<>>          mCompressedNetworkPeer;    // +0x2C
            gstd::unique_ptr<unknown_t<>>          mBatchedNetworkPeer;    // +0x30
            NetworkPeer                           *mPeer;    // +0x34
            gstd::chrono::steady_clock::time_point m0x38;    // +0x38
            bool                                   should_close_connection;    // +0x40
            // padding +0x44

            Connection(const NetworkIdentifier &id, NetworkPeer *peer, s64 ns, bool p4, NetworkStatistics *networkStatistics)
            {
            }
        };

    public:
        // FUN_0x27340C
        // +0x8
        void onNewIncomingConnection(const NetworkIdentifier &id, NetworkPeer *peer) override;

        // FUN_0x273544
        // +0xC
        void onNewOutgoingConnection(const NetworkIdentifier &id, NetworkPeer *peer) override;

        // FUN_0x273170
        // FUN_0x273168
        // +0x10
        void onConnectionClosed(const NetworkIdentifier &id, const gstd::string &message, bool skipMessage) override;

        // FUN_0x273714
        // +0x14
        void onUnableToConnect() override;

        // FUN_0x74A4E0
        // +0xC
        u16 getDefaultGamePort() const override;

        // FUN_0x74A4E8
        // +0x10
        u16 getDefaultGamePortv6() const override;

        // FUN_0x74AE14
        // +0x8
        void onNewIncomingLocalConnection(const NetworkIdentifier &id, NetworkPeer *peer) override;

        // FUN_0x74AE70
        // +0xC
        void onNewOutgoingLocalConnection(const NetworkIdentifier &id, NetworkPeer *peer) override;

    public:
        NetworkIdentifier getLocalNetworkId();
        NetworkIdentifier getServerId();
        void              send(const NetworkIdentifier &id, const Packet &packet);
        bool              isServer();
        bool              connect(Social::GameConnectionInfo target, Social::GameConnectionInfo backup);

        void setNetEventCallback(NetEventCallback *callback);

    public:
    private:
        // 0x9AB968
        // 0x9AB9A0
        // 0x9AB9BC

        gstd::unique_ptr<RakNetInstance>      mRakNetInstance;    // +0xC
        gstd::unique_ptr<LocalConnector>      mLocalConnector;    // +0x10
        gstd::unique_ptr<RakNetServerLocator> mRakNetServerLocator;    // +0x14 別のローカル専用のものに置き変わってる可能性あり。
        gstd::unique_ptr<UPNPInterface>       mUPNPInterface;    // +0x18
        gstd::vector<Connection>              mConnections;    // +0x1C
        NetworkStatistics                    *mNetworkStatistics;    // +0x28
        NetEventCallback                     *mNetEventCallback;    // +0x2C
        unknown_map_t                         m0x30;    // +0x30
        unknown_map_t                         m0x4C;    // +0x4C
        char                                  m0x68;    // +0x68
        u16                                   mDefaultGamePort;    // +0x6A 19132
        u16                                   mDefaultGamePortv6;    // +0x6C 19133
    };
}    // namespace MC3DSPluginFramework