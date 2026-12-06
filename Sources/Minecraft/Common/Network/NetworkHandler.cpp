#include "NetworkHandler.hpp"
#include "BinaryStream.hpp"
#include "NetworkPeer.hpp"
#include "NetworkStatistics.hpp"
#include "Packet/Packet.hpp"
#include "RakNetServerLocator.hpp"
#include "UPNPInterface.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x27340C
    // +0x8
    void NetworkHandler::onNewIncomingConnection(const NetworkIdentifier &id, NetworkPeer *peer)
    {
    }

    // FUN_0x273544
    // +0xC
    void NetworkHandler::onNewOutgoingConnection(const NetworkIdentifier &id, NetworkPeer *peer)
    {
    }

    // FUN_0x273170
    // FUN_0x273168
    // +0x10
    void NetworkHandler::onConnectionClosed(const NetworkIdentifier &id, const gstd::string &message, bool skipMessage)
    {
    }

    // FUN_0x273714
    // +0x14
    void NetworkHandler::onUnableToConnect()
    {
        if (mNetEventCallback)
            mNetEventCallback->onUnableToConnect();
    }

    // FUN_0x74A4E0
    // +0xC
    u16 NetworkHandler::getDefaultGamePort() const
    {
        return mDefaultGamePort;
    }

    // FUN_0x74A4E8
    // +0x10
    u16 NetworkHandler::getDefaultGamePortv6() const
    {
        return mDefaultGamePortv6;
    }

    // FUN_0x74AE14
    // +0x8
    void NetworkHandler::onNewIncomingLocalConnection(const NetworkIdentifier &id, NetworkPeer *peer)
    {
    }

    // FUN_0x74AE70
    // +0xC
    void NetworkHandler::onNewOutgoingLocalConnection(const NetworkIdentifier &id, NetworkPeer *peer)
    {
    }

    // FUN_0x6CD334
    NetworkIdentifier NetworkHandler::getLocalNetworkId()
    {
        return reinterpret_cast<NetworkIdentifier (*)(NetworkHandler *)>(0x6CD334)(this);
    }

    // FUN_0x6CD21C
    NetworkIdentifier NetworkHandler::getServerId()
    {
        return reinterpret_cast<NetworkIdentifier (*)(NetworkHandler *)>(0x6CD21C)(this);
    }

    // FUN_0x273758
    void NetworkHandler::send(const NetworkIdentifier &id, const Packet &packet)
    {
        for (auto &connection : mConnections)
        {
            if (connection.should_close_connection || !(connection.mId == id))
                continue;

            NetworkPeer *peer = connection.mPeer;

            if (peer)
            {
                BinaryStream stream;
                stream.writeUnsignedVarInt(packet.getId());
                packet.write(stream);

                if (mNetworkStatistics)
                    mNetworkStatistics->packetSent(id, packet, stream);

                peer->sendPacket(stream.getAndReleaseData(), packet.mReliability, 0);
            }

            return;
        }
    }

    // FUN_0x6CD438
    bool NetworkHandler::isServer()
    {
        return reinterpret_cast<bool (*)(NetworkHandler *)>(0x6CD438)(this);
    }

    // FUN_0x2738F8
    bool NetworkHandler::connect(Social::GameConnectionInfo target, Social::GameConnectionInfo backup)
    {
        if (target.mType == Social::ConnectionType::Local)
        {
            if (!mLocalConnector->connect())
            {
                ASSERT_FALSE("If this connection type fails then we're doing something wrong. The server should exist.");
                return false;
            }

            return true;
        }

        return mRakNetInstance->connect(target, backup);
    }

    void NetworkHandler::setNetEventCallback(NetEventCallback *callback)
    {
        mNetEventCallback = callback;
    }
}    // namespace MC3DSPluginFramework