#include "LoopbackPacketSender.hpp"
#include "Minecraft/Common/World/Entity/Player/Player.hpp"
#include "NetworkHandler.hpp"

namespace MC3DSPluginFramework
{
    LoopbackPacketSender::LoopbackPacketSender(NetworkHandler &handler) :
        mNetworkHandler(handler)
    {
    }

    // FUN_0x3F4908
    // +0x8
    void LoopbackPacketSender::send(const Packet &packet)
    {
        if (mNetworkHandler.isServer())
            sendBroadcast(NetworkIdentifier(), packet);
        else
            send(mNetworkHandler.getServerId(), packet);
    }

    // FUN_0x3F46C4
    // +0xC
    void LoopbackPacketSender::send(const NetworkIdentifier &id, const Packet &packet)
    {
        ASSERT_MAIN_THREAD;

        if (id == mNetworkHandler.getLocalNetworkId())
        {
            mLoopbackCallbacks.erase(std::remove(mLoopbackCallbacks.begin(), mLoopbackCallbacks.end(), nullptr), mLoopbackCallbacks.end());

            for (auto callback : mLoopbackCallbacks)
                if (callback)
                    packet.handle(mNetworkHandler.getLocalNetworkId(), *callback);

            return;
        }

        mNetworkHandler.send(id, packet);
    }

    // FUN_0x3F4408
    // +0x10
    void LoopbackPacketSender::sendBroadcast(const NetworkIdentifier &id, const Packet &packet)
    {
        if (!mUserList)
            return;

        for (auto &player : *mUserList)
            if (player->getClientId() != id)
                send(player->getClientId(), packet);
    }

    // FUN_0x3F44B8
    // +0x14
    void LoopbackPacketSender::sendBroadcast(const Packet &packet)
    {
        if (!mUserList)
            return;

        for (auto &player : *mUserList)
            send(player->getClientId(), packet);
    }

    void LoopbackPacketSender::setUserList(gstd::vector<gstd::unique_ptr<Player>> *list)
    {
        mUserList = list;
    }

    // FUN_0x3F4520
    void LoopbackPacketSender::addLoopbackCallback(NetEventCallback &callback)
    {
        mLoopbackCallbacks.push_back(&callback);
    }

    // FUN_0x3F4694
    void LoopbackPacketSender::removeLoopbackCallback(NetEventCallback &callback)
    {
        for (auto &c : mLoopbackCallbacks)
        {
            if (c == &callback)
                c = nullptr;
        }
    }
}    // namespace MC3DSPluginFramework