#include "RakNetInstance.hpp"
#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/src-deps/Raknet/RakPeer.hpp"
#include "NetworkHandler.hpp"
#include <algorithm>

namespace MC3DSPluginFramework
{
    // FUN_0x23A9AC
    RakPeerHelper::RakPeerHelper(RakPeerHelper::IPSupportInterface *ipSupportInterface) :
        mStartUpResult(RakNet::StartupResult::STARTUP_OTHER_FAILURE),
        mIPSupportInterface(ipSupportInterface),
        mConnectionIndices { -1, -1 },
        mBoundPorts({})
    {
    }

    // FUN_0x6C3134
    int RakPeerHelper::getConnectionIndex(const Social::GameConnectionInfo &info)
    {
        if (info.mType != Social::ConnectionType::IPv6 || mConnectionIndices[1] < 0)
            return mConnectionIndices[0];

        return mConnectionIndices[1];
    }

    // FUN_0x23A79C
    RakNet::StartupResult RakPeerHelper::peerStartup(RakNet::RakPeer *peer, int maxConnections, u16 portv4, u16 portv6)
    {
        if (!peer)
            return RakNet::StartupResult::STARTUP_OTHER_FAILURE;

        RakNet::SocketDescriptor v4(portv4, nullptr);
        RakNet::SocketDescriptor v6(portv6, nullptr);

        if (-1 < mConnectionIndices[0])
            portv4 = mBoundPorts[mConnectionIndices[0]];

        if (-1 < mConnectionIndices[1])
            portv6 = mBoundPorts[mConnectionIndices[1]];

        mConnectionIndices[1] = 1;
        mConnectionIndices[0] = 0;

        v4.socketFamily = 2;
        v4.port         = portv4;
        v6.port         = portv6;

        RakNet::StartupResult res = peer->Startup(maxConnections, &v4, 1, 0xFFFE7961);
        mStartUpResult            = res;

        if (res == RakNet::StartupResult::SOCKET_FAMILY_NOT_SUPPORTED)
            Runtime::__terminate();

        mConnectionIndices[1] = -1;

        if (res == RakNet::StartupResult::SOCKET_PORT_ALREADY_IN_USE)
        {
            LOG_V(0x20, LogLevel::Info, "[IP Support] Port bound by another process, use random instead.\n");
            v4.port        = 0;
            mStartUpResult = peer->Startup(maxConnections, &v4, 1, 0xFFFE7961);
        }
        if ((res & 0xff) < 2)
        {
            RakNet::SystemAddress addr = peer->GetMyBoundAddress(0);
            this->mBoundPorts[0]       = addr.debugPort;
        }

        char *state_v6;
        char *state_v4;
        u16   _port_v6 = 0xFFFF;
        u16   _port_v4;

        if (-1 < mConnectionIndices[1])
            _port_v6 = mBoundPorts[mConnectionIndices[1]];

        if (mConnectionIndices[1] < 0)
            state_v6 = "false";
        else
            state_v6 = "true";

        if (mConnectionIndices[0] < 0)
        {
            state_v4 = "false";
            _port_v4 = 0xFFFF;
        }
        else
        {
            state_v4 = "true";
            _port_v4 = mBoundPorts[mConnectionIndices[0]];
        }

        LOG_V(0x20, LogLevel::Info, "[IP Support] v4(%s:%d), v6(%s:%d)\n", state_v4, _port_v4, state_v6, _port_v6);

        return mStartUpResult;
    }

    // FUN_0x287EF8
    bool RakNetInstance::connect(Social::GameConnectionInfo &target, const Social::GameConnectionInfo &backup)
    {
        ASSERT(!mIsServer, "Don't use this on the server. If you tried to do NAT punch, use the method dedicated for that.");

        if (mIsServer)
            return false;

        if (target.mType == Social::ConnectionType::UnknownIP)
        {
            LOG_V(0x20, LogLevel::Info, "[CONNECT] Resolving unknown connection type %s|%d\r\n", target.mIp.c_str(), target.mPort);

            RakNet::SystemAddress addr = RakNet::UNASSIGNED_SYSTEM_ADDRESS;
            if (!addr.FromStringExplicitPort(target.mIp.c_str(), (u16)target.mPort))
                return false;

            target = Social::GameConnectionInfo(addr.GetIPVersion() == 6 ? Social::ConnectionType::IPv6 : Social::ConnectionType::IPv4, addr.ToString(false, '|'), addr.GetPortNetworkOrder(), "", target.m0x10, target.m0x14, target.m0x18, target.m0x1C);
        }

        mBackupGameConnection = backup;
        mConnectedGameInfo    = target;
        mIsLoggedIn           = false;

        LOG_V(0x20, LogLevel::Info, "[CONNECT] Connecting via %s to %s|%d\r\n", target.typeAsString(), target.mIp.c_str());

        if (target.mType == Social::ConnectionType::UPNP || target.mType == Social::ConnectionType::IPv4 || target.mType == Social::ConnectionType::IPv6)
        {
            RakNet::StartupResult res = RakNet::RAKNET_STARTED;

            if (!mPeer->IsActive())
                res = mRakPeerHelper.peerStartup(mPeer, 1, mIPSupportInterface->getDefaultGamePort(), mIPSupportInterface->getDefaultGamePortv6());

            mIsServer   = false;
            mIsLoggedIn = false;

            if (res <= RakNet::RAKNET_ALREADY_STARTED)
                return mPeer->Connect(target.mIp.c_str(), target.mPort, nullptr, 0, nullptr, mRakPeerHelper.getConnectionIndex(target), 12, 500, 0) == RakNet::StartupResult::RAKNET_STARTED;
        }

        return false;
    }

    // FUN_0x286F1C
    void RakNetInstance::disconnect()
    {
        for (auto &peer : mPeers)
            mNetworkHandler->onConnectionClosed(peer->mId, "Disconnected", false);

        mPeers.clear();

        mPeer->SetMaximumIncomingConnections(0);
        mPeer->Shutdown(100, 0, RakNet::PacketPriority::LOW_PRIORITY);

        mIsServer   = false;
        mIsLoggedIn = true;
    }

    // FUN_0x28735
    void RakNetInstance::onAppResumed()
    {
        if (!mWasHostWhenSuspended)
            return;

        if (mIsServer)
            return;

        u16 portv4         = ipv4Port;
        u16 portv6         = ipv6Port;
        int maxConnections = maxNumConnections;

        if (!mPeer->IsActive())
            mRakPeerHelper.peerStartup(mPeer, std::max(maxConnections, 1), ipv4Port, ipv6Port);

        ipv4Port          = portv4;
        ipv6Port          = portv6;
        maxNumConnections = maxConnections;

        mPeer->SetMaximumIncomingConnections(maxConnections & 0xFFFF);

        mIsServer   = true;
        mIsLoggedIn = false;

        Social::GameConnectionInfo &info = *(Social::GameConnectionInfo *)0xAC67C0;
        mConnectedGameInfo               = info;
    }

}    // namespace MC3DSPluginFramework