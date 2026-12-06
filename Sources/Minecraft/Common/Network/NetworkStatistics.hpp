#pragma once

#include "Minecraft/gstd/gstd_string.hpp"

namespace MC3DSPluginFramework
{
    class BinaryStream;
    class Packet;
    class NetworkIdentifier;
    class NetworkPeer;

    class NetworkStatistics
    {
    public:
        NetworkStatistics();
        virtual ~NetworkStatistics();

        virtual void packetSent(const NetworkIdentifier &id, const Packet &packet, const BinaryStream &stream);    // +0x8
        virtual void packetReceived(const NetworkIdentifier &id, const Packet &packet, const BinaryStream &stream);    // +0xC
        virtual void dataSent(const NetworkIdentifier &id, const gstd::string &data);    // +0x10
        virtual void dataReceived(const NetworkIdentifier &id, const gstd::string &data);    // +0x14
    private:
        // 0x9B7F44
    };
}    // namespace MC3DSPluginFramework