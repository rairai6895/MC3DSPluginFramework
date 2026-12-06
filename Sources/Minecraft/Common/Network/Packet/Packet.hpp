#pragma once

#include "../../Client/Network/ClientNetworkHandler.hpp"
#include "../BinaryStream.hpp"
#include "../NetworkIdentifier.hpp"
#include "../NetworkPeer.hpp"

namespace MC3DSPluginFramework
{
    enum class PacketPriority : char {
        Immediate = 0,
        High      = 1,
        Medium    = 2,
        Low       = 3,
        Count     = 4,
    };

    class Packet
    {
        USE_GAME_ALLOCATOR
    public:
        Packet() = default;
        Packet(char compressible, char reliability);

        virtual ~Packet() = default;

        virtual int          getId() const                                                         = 0;    // +0x8
        virtual gstd::string getName() const                                                       = 0;    // +0xC
        virtual void         write(BinaryStream &stream) const                                     = 0;    // +0x10
        virtual void         read(ReadOnlyBinaryStream &stream)                                    = 0;    // +0x14
        virtual void         handle(const NetworkIdentifier &id, NetEventCallback &callback) const = 0;    // +0x18
        virtual void         vFunc0x1C()                                                           = delete;

    public:
        PacketPriority           mCompressible = PacketPriority::Medium;    // +0x4
        NetworkPeer::Reliability mReliability  = NetworkPeer::Reliability::ReliableOrdered;    // +0x5
    };

    class SendEntityMotionPacket : public Packet
    {
    public:
        virtual ~SendEntityMotionPacket();

        int getId() const override
        {
            return 0x28;
        }

        virtual gstd::string getName() const override
        {
            return "SetEntityMotionPacket";
        }

    private:
    };
}    // namespace MC3DSPluginFramework