#pragma once

#include "DataStructures/DS_List.hpp"
#include "DataStructures/DS_MemoryPool.hpp"
#include "DataStructures/DS_Queue.hpp"
#include "DataStructures/DS_ThreadsafeAllocatingQueue.hpp"
#include "RakNetTime.hpp"

namespace MC3DSPluginFramework::RakNet
{
    typedef u32            BitSize_t;
    typedef unsigned short SystemIndex;

    enum StartupResult {
        RAKNET_STARTED,
        RAKNET_ALREADY_STARTED,
        INVALID_SOCKET_DESCRIPTORS,
        INVALID_MAX_CONNECTIONS,
        SOCKET_FAMILY_NOT_SUPPORTED,
        SOCKET_PORT_ALREADY_IN_USE,
        SOCKET_FAILED_TO_BIND,
        SOCKET_FAILED_TEST_SEND,
        PORT_CANNOT_BE_ZERO,
        FAILED_TO_CREATE_NETWORK_THREAD,
        COULD_NOT_GENERATE_GUID,
        STARTUP_OTHER_FAILURE
    };

    enum ConnectionAttemptResult {
        CONNECTION_ATTEMPT_STARTED,
        INVALID_PARAMETER,
        CANNOT_RESOLVE_DOMAIN_NAME,
        ALREADY_CONNECTED_TO_ENDPOINT,
        CONNECTION_ATTEMPT_ALREADY_IN_PROGRESS,
        SECURITY_INITIALIZATION_FAILED
    };

    enum PublicKeyMode {
        PKM_INSECURE_CONNECTION,
        PKM_ACCEPT_ANY_PUBLIC_KEY,
        PKM_USE_KNOWN_PUBLIC_KEY,
        PKM_USE_TWO_WAY_AUTHENTICATION
    };

    struct PublicKey
    {
        PublicKeyMode publicKeyMode;
        char         *remoteServerPublicKey;
        char         *myPublicKey;
        char         *myPrivateKey;
    };

    class SystemAddress
    {
    public:
        char  sin_family;    // +0x0 (2 = AF_INET)
        short sin_port;    // +0x2 ネットワークバイトオーダー
        int   sin_addr;    // +0x4
        short debugPort;    // +0x8 ホストオーダーのポート
        short systemIndex;    // +0xA 初期値 0xFFFF

        bool FromString(const char *str, char portDelineator);

        SystemAddress();
        SystemAddress(const char *addr, short port);

        bool operator<(const SystemAddress &rhs) const;
        bool operator==(const SystemAddress &rhs) const;
        bool EqualsExcludingPort(const SystemAddress &rhs) const;

        int ToInteger() const;

        // 4: IPv4, 6:IPv6
        int GetIPVersion() const;

        void        ToString(bool writePort, char *dest, char portDelineator) const;
        const char *ToString(bool writePort, char portDelineator) const;
        u16         GetPortNetworkOrder() const;

        bool FromStringExplicitPort(const char *ip, u16 port);
    };

    static inline SystemAddress &UNASSIGNED_SYSTEM_ADDRESS = *(SystemAddress *)0xB2BCCC;
    // 0xB2B180
    // 0xB2BCCC

    struct RakNetGUID
    {
        u64         g;
        mutable u16 systemIndex;

        bool operator==(const RakNetGUID &rhs) const;
        bool operator!=(const RakNetGUID &rhs) const;
    };

    static inline RakNetGUID &UNASSIGNED_RAKNET_GUID = *(RakNetGUID *)0xB2BCD8;

    struct AddressOrGUID
    {
        RakNetGUID    rakNetGuid;    // +0x0
        SystemAddress systemAddress;    // +0x10

        bool IsUndefined() const
        {
            return rakNetGuid == UNASSIGNED_RAKNET_GUID && systemAddress == UNASSIGNED_SYSTEM_ADDRESS;
        }
    };

    struct RemoteSystemIndex
    {
        u32                index;
        RemoteSystemIndex *next;
    };

    enum PacketReliability {
        UNRELIABLE,
        UNRELIABLE_SEQUENCED,
        RELIABLE,
        RELIABLE_ORDERED,
        RELIABLE_SEQUENCED,
        UNRELIABLE_WITH_ACK_RECEIPT,
        RELIABLE_WITH_ACK_RECEIPT,
        RELIABLE_ORDERED_WITH_ACK_RECEIPT,
        NUMBER_OF_RELIABILITIES
    };
    // 0xB2B190

    enum PacketPriority {
        IMMEDIATE_PRIORITY,
        HIGH_PRIORITY,
        MEDIUM_PRIORITY,
        LOW_PRIORITY,
        NUMBER_OF_PRIORITIES
    };

    enum ConnectionState {
        IS_PENDING,
        IS_CONNECTING,
        IS_CONNECTED,
        IS_DISCONNECTING,
        IS_SILENTLY_DISCONNECTING,
        IS_DISCONNECTED,
        IS_NOT_CONNECTED
    };

    struct Packet
    {
        SystemAddress systemAddress;    // +0x0
        RakNetGUID    guid;    // +0x10
        size_t        length;    // +0x20
        size_t        bitSize;    // +0x24
        char         *data;    // +0x28
        bool          deleteData;
        bool          wasGeneratedLocally;
    };

    struct PingAndClockDifferential
    {
        u16  pingTime;    // +0x0
        Time clockDifferential;    // +0x8
    };

    class RNS2_3DS;

    struct SocketQueryOutput
    {
        SocketQueryOutput() {}
        ~SocketQueryOutput() {}
        DataStructures::List<RNS2_3DS *> sockets;
    };

    struct SocketDescriptor
    {
        SocketDescriptor(u16 _port, char *_hostAddress);

        u16  port;    // +0x0
        char hostAddress[32];    // +0x2
        s16  socketFamily;    // +0x22
        u16  remotePortRakNetWasStartedOn_PS3_PSP2;    // +0x24
        s32  chromeInstance;    // +0x28
        bool blockingSocket;    // +0x2C
        u32  extraSocketOptions;    // +0x30
    };

}    // namespace MC3DSPluginFramework::RakNet