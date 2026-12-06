#include "LocalConnector.hpp"

namespace MC3DSPluginFramework
{

    // FUN_0x321FA4
    // +0x8
    void LocalNetworkPeer::sendPacket(const gstd::string &data, Reliability reliability, int compressibility)
    {
    }

    // FUN_0x321FD8
    // +0xC
    NetworkPeer::DataStatus LocalNetworkPeer::receivePacket(gstd::string &outData)
    {
        if (mPackets.empty())
            return DataStatus::NoData;

        outData = *mPackets.begin();
        mPackets.erase(mPackets.begin());

        return DataStatus::HasData;
    }

    // FUN_0x3223AC
    // +0x10
    NetworkPeer::NetworkStatus LocalNetworkPeer::getNetworkStatus()
    {
    }

    // FUN_0x26D170
    LocalNetworkPeer *LocalConnector::onNewIncomingConnection(LocalConnector *remote)
    {
        NetworkIdentifier id   = remote->mLocalId;
        LocalNetworkPeer *peer = mConnections.emplace_back(remote, gstd::make_unique<LocalNetworkPeer>()).second.get();
        mCallbackQueue.push_back([this, id, peer] { mCallbacks->onNewIncomingLocalConnection(id, peer); });

        return peer;
    }

    // FUN_0x26D3E0
    bool LocalConnector::connect()
    {
        LocalConnector *host = mHostConnector;

        if (!host)
            return false;

        LocalNetworkPeer *remotePeer = host->onNewIncomingConnection(this);
        NetworkIdentifier id         = host->mLocalId;
        LocalNetworkPeer *peer       = mConnections.emplace_back(host, gstd::make_unique<LocalNetworkPeer>()).second.get();

        peer->setRemote(remotePeer);
        remotePeer->setRemote(peer);

        mCallbackQueue.push_back([this, id, peer] { mCallbacks->onNewIncomingLocalConnection(id, peer); });

        return true;
    }
}    // namespace MC3DSPluginFramework