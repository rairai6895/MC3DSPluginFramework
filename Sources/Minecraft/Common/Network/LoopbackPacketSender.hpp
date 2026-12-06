#pragma once

#include "../Client/Network/ClientNetworkHandler.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Packet/Packet.hpp"

namespace MC3DSPluginFramework
{
    class NetworkHandler;
    class Player;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\LoopbackPacketSender.cpp"
    class LoopbackPacketSender
    {
    public:
        LoopbackPacketSender(NetworkHandler &handler);
        virtual ~LoopbackPacketSender() = default;

        // FUN_0x3F4908
        // +0x8
        virtual void send(const Packet &packet);

        // FUN_0x3F46C4
        // +0xC
        virtual void send(const NetworkIdentifier &id, const Packet &packet);

        // FUN_0x3F4408
        // +0x10
        virtual void sendBroadcast(const NetworkIdentifier &id, const Packet &packet);

        // FUN_0x3F44B8
        // +0x14
        virtual void sendBroadcast(const Packet &packet);

        // FUN_0x273890
        // +0x18
        virtual void flush(const NetworkIdentifier &id);

    public:
        void setUserList(gstd::vector<gstd::unique_ptr<Player>> *list);
        void addLoopbackCallback(NetEventCallback &callback);
        void removeLoopbackCallback(NetEventCallback &callback);

    private:
        // 0x9BEA88

        NetworkHandler                         &mNetworkHandler;    // +0x4
        gstd::vector<NetEventCallback *>        mLoopbackCallbacks;    // +0x8
        gstd::vector<gstd::unique_ptr<Player>> *mUserList;    // +0x14
    };
}    // namespace MC3DSPluginFramework