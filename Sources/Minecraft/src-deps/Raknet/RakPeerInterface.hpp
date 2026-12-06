#pragma once

#include "RakNetStatistics.hpp"
#include "RakNetTypes.hpp"

namespace MC3DSPluginFramework::RakNet
{

    class BitStream;
    class PublicKey;
    class SocketDescriptor;

    class RakPeerInterface
    {
    public:
        // +0x0
        virtual ~RakPeerInterface();

        // +0x8
        virtual StartupResult Startup(int maxConnections, SocketDescriptor *socketDescriptors, int socketDescriptorCount, int threadPriority);

        // +0xC
        virtual void SetMaximumIncomingConnections(int set);

        // +0x10
        virtual int GetMaximumIncomingConnections();

        virtual void vFunc0x14() = delete;

        // +0x18
        virtual ConnectionAttemptResult Connect(const char *host, u16 remotePort, const char *passwordData, int passwordDataLength, PublicKey *publicKey, u32 connectionSocketIndex, u32 sendConnectionAttemptCount, u32 timeBetweenSendConnectionAttemptsMS, TimeMS timeoutTime);

        // +0x1C
        virtual void Shutdown(int blockDuration, u8 orderingChannel, PacketPriority disconnectionNotificationPriority);

        // +0x20
        virtual bool IsActive();

        // +0x24
        virtual int IncrementNextSendReceipt();

        // +0x28
        virtual u32 Send(const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, AddressOrGUID systemIdentifier, bool broadcast, u32 forceReceiptNumber);

        // +0x2C
        virtual void SendLoopback(const char *data, size_t length);

        // +0x30
        virtual u32 Send(const BitStream &bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, AddressOrGUID systemIdentifier, bool broadcast, int forceReceiptNumber);

        // +0x34
        virtual Packet *Receive();

        // +0x38
        virtual void DeallocatePacket(Packet *packet);

        virtual void vFunc0x3C() = delete;

        // +0x40
        virtual void CloseConnection(const AddressOrGUID target, bool sendDisconnectionNotification, char orderingChannel, int disconnectionNotificationPriority);

        // +0x44
        virtual ConnectionState GetConnectionState(const AddressOrGUID systemIdentifier);

        // +0x48
        virtual int GetIndexFromSystemAddress(const SystemAddress target);

        virtual void vFunc0x4C() = delete;
        virtual void vFunc0x50() = delete;
        virtual void vFunc0x54() = delete;

        // +0x58
        virtual void AddToBanList(const char *IP, TimeMS milliseconds);

        virtual void vFunc0x5C() = delete;
        virtual void vFunc0x60() = delete;

        // +0x64
        virtual bool IsBanned(const char *IP);

        virtual void vFunc0x68() = delete;
        virtual void vFunc0x6C() = delete;
        virtual void vFunc0x70() = delete;

        // +0x74
        virtual int GetAveragePing(const AddressOrGUID systemIdentifier);

        // +0x78
        virtual int GetLastPing(const AddressOrGUID systemIdentifier) const;

        // +0x7C
        virtual void SetOccasionalPing(bool doPing) const;

        virtual void vFunc0x80() = delete;

        // +0x84
        virtual SystemAddress GetInternalID(const SystemAddress systemAddress, int index);

        virtual void vFunc0x88() = delete;
        virtual void vFunc0x8C() = delete;

        // +0x90
        virtual const RakNetGUID GetMyGUID() const;

        // +0x94
        virtual void ResetMyGUID();

        // +0x98
        virtual SystemAddress GetMyBoundAddress(int socketIndex);

        // +0x9C
        virtual const RakNetGUID &GetGuidFromSystemAddress(const SystemAddress input) const;

        // +0xA0
        virtual SystemAddress GetSystemAddressFromGuid(const RakNetGUID input) const;

        virtual void vFunc0xA4() = delete;

        // +0xA8
        virtual void SetTimeoutTime(TimeMS timeMS, const SystemAddress target);

        virtual void vFunc0xAC() = delete;
        virtual void vFunc0xB0() = delete;
        virtual void vFunc0xB4() = delete;
        virtual void vFunc0xB8() = delete;
        virtual void vFunc0xBC() = delete;
        virtual void vFunc0xC0() = delete;
        virtual void vFunc0xC4() = delete;
        virtual void vFunc0xC8() = delete;
        virtual void vFunc0xCC() = delete;
        virtual void vFunc0xD0() = delete;
        virtual void vFunc0xD4() = delete;
        virtual void vFunc0xD8() = delete;
        virtual void vFunc0xDC() = delete;
        virtual void vFunc0xE0() = delete;
        virtual void vFunc0xE4() = delete;

        // 0xE8
        virtual void PushBackPacket(Packet *packet, bool pushAtHead);

        virtual void vFunc0xEC() = delete;
        virtual void vFunc0xF0() = delete;
        virtual void vFunc0xF4() = delete;

        // 0xF8
        virtual RNS2_3DS *GetSocket(const SystemAddress target);

        virtual void vFunc0xFC()  = delete;
        virtual void vFunc0x100() = delete;
        virtual void vFunc0x104() = delete;
        virtual void vFunc0x108() = delete;
        virtual void vFunc0x10C() = delete;
        virtual void vFunc0x110() = delete;
        virtual void vFunc0x114() = delete;

        // +0x118
        virtual RakNetStatistics *GetStatistics(const SystemAddress systemAddress, RakNetStatistics *rns);

        virtual void vFunc0x11C() = delete;

        // +0x120
        virtual bool RunUpdateCycle(BitStream &updateBitStream);

        virtual void vFunc0x124() = delete;

    public:
        RakPeerInterface *GetInstance();

    private:
    };
}    // namespace MC3DSPluginFramework::RakNet