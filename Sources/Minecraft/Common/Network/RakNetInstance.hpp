#pragma once

#include "../Client/Social/GameConnectionInfo.hpp"
#include "Connector.hpp"
#include "Minecraft/src-deps/Raknet/RakNetTypes.hpp"
#include "NetworkIdentifier.hpp"
#include "NetworkPeer.hpp"

namespace MC3DSPluginFramework
{
    namespace RakNet
    {
        class RakPeerInterface;
        struct SocketDescriptor;
        class RakPeer;
    }    // namespace RakNet

    class NetworkHandler;

    class RakPeerHelper
    {
    public:
        class IPSupportInterface
        {
        public:
            virtual ~IPSupportInterface() = default;    // +0x0
            virtual void vFunc0x8()       = delete;    // +0x8
            virtual u16  getDefaultGamePort() const;    // +0xC
            virtual u16  getDefaultGamePortv6() const;    // +0x10
        };

    public:
        RakPeerHelper(RakPeerHelper::IPSupportInterface *ipSupportInterface);

        int                   getConnectionIndex(const Social::GameConnectionInfo &info);
        RakNet::StartupResult peerStartup(RakNet::RakPeer *peer, int maxConnections, u16 portv4, u16 portv6);

    private:
        RakNet::StartupResult mStartUpResult;    // +0x0
        s32                   mConnectionIndices[2];    // +0x4
        u16                   mBoundPorts[2];    // +0x8
        IPSupportInterface   *mIPSupportInterface;    // +0x10
    };

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\RakNetInstance.cpp"
    class RakNetInstance
    {
    public:
        struct RakNetNetworkPeer : public NetworkPeer
        {
            RakNet::RakPeerInterface  *mRakPeer;    // +0x4
            NetworkIdentifier          mId;    // +0x8
            gstd::string               mSendBuffer;    // +0x28
            gstd::vector<gstd::string> mReadBuffers;    // +0x2C
            int                        mApproximateMaxBps;    // +0x38
            int                        mLastPing;    // +0x3C
            int                        mAveragePing;    // +0x40
        };

    public:
        bool connect(Social::GameConnectionInfo &target, const Social::GameConnectionInfo &backup);
        void disconnect();

    public:
        virtual void onAppResumed();

    private:
        // 0x9ACAE8

        NetworkHandler                                    *mNetworkHandler;    // +0x4
        NetworkIdentifier                                  mNATPunchServerId;    // +0x8
        Social::GameConnectionInfo                         mBackupGameConnection;    // +0x28
        bool                                               mTryBackupConnection;    // +0x48
        RakNet::RakPeer                                   *mPeer;    // +0x4C
        NetworkIdentifier                                  mServerId;    // +0x50
        Connector::NatPunchInfo                            mNatPunchInfo;    // +0x70
        RakPeerHelper                                      mRakPeerHelper;    // +0x90
        RakPeerHelper::IPSupportInterface                 *mIPSupportInterface;    // +0xA4
        bool                                               mIsServer;    // +0xA8
        bool                                               mIsLoggedIn;    // +0xA9
        Social::GameConnectionInfo                         mConnectedGameInfo;    // +0xAC
        gstd::vector<gstd::unique_ptr<RakNetNetworkPeer>>  mPeers;    //        +0xCC
        gstd::vector<Connector::ConnectionStateListener *> mConnectionStateListeners;    // +0xD8
        bool                                               mWasHostWhenSuspended;    // +0xE4
        u16                                                ipv4Port;    // +0xE6
        u16                                                ipv6Port;    // +0xE8
        int                                                maxNumConnections;    // +0xEC
        gstd::string                                       mResolvedIP;    // +0xF0

        // padding +0xF4
    };
}    // namespace MC3DSPluginFramework