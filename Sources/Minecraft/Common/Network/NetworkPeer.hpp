#pragma once

#include "Minecraft/gstd/gstd_string.hpp"

namespace MC3DSPluginFramework
{
    class NetworkPeer
    {
        USE_GAME_ALLOCATOR
    public:
        enum class DataStatus : char {
            HasData    = 0,
            NoData     = 1,
            BrokenData = 2,
        };

        enum class Reliability : char {
            Reliable            = 0,
            ReliableOrdered     = 1,
            Unreliable          = 2,
            UnreliableSequenced = 3,
        };

        struct NetworkStatus
        {
        };

    public:
        // +0x0
        virtual ~NetworkPeer();

        // +0x8
        virtual void sendPacket(const gstd::string &data, Reliability reliability, int compressibility);

        // +0xC
        virtual DataStatus receivePacket(gstd::string &outData);

        // +0x10
        virtual NetworkStatus getNetworkStatus();

    private:
    };

    class CompressedNetworkPeer : public NetworkPeer
    {
        USE_GAME_ALLOCATOR
    public:
        // +0x0
        ~CompressedNetworkPeer() override;

        // FUN_0x40A230
        // +0x8
        void sendPacket(const gstd::string &data, Reliability reliability, int compressibility) override;

        // FUN_0x40A350
        // +0xC
        DataStatus receivePacket(gstd::string &outData) override;

        // FUN_0x40A440
        // +0x10
        NetworkStatus getNetworkStatus() override;

    private:
    };
}    // namespace MC3DSPluginFramework