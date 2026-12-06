#pragma once

#include "BitStream.hpp"
#include "NetworkAdapter.hpp"
#include "PluginInterface2.hpp"
#include "RakNetSocket2_3DS.hpp"
#include "RakPeerInterface.hpp"
#include "ReliabilityLayer.hpp"
#include "SignaledEvent.hpp"
#include "SimpleMutex.hpp"

namespace MC3DSPluginFramework::RakNet
{
    struct RemoteSystemStruct
    {
        // FUN_0x618D08
        RemoteSystemStruct();

        bool                     isActive;    // +0x0
        SystemAddress            systemAddress;    // +0x4
        SystemAddress            myExternalSystemAddress;    // +0x10
        SystemAddress            theirInternalSystemAddress[20];    // +0x1C
        ReliabilityLayer         reliabilityLayer;    // +0x110
        bool                     weInitiatedTheConnection;    // +0x1188
        PingAndClockDifferential pingAndClockDifferential[5];    // +0x1190
        Time                     pingAndClockDifferentialWriteIndex;    // +0x11E0
        u16                      lowestPing;    // +0x11E8
        Time                     nextPingTime;    // +0x11F0
        Time                     lastReliableSend;    // +0x11F8
        Time                     connectionTime;    // +0x1200
        RakNetGUID               guid;    // +0x1208
        int                      MTUSize;    // +0x1218
        RNS2_3DS                *rakNetSocket;    // +0x121C
        SystemIndex              remoteSystemIndex;    // +0x1220

        enum ConnectMode : u8 {
            NO_ACTION,
            DISCONNECT_ASAP,
            DISCONNECT_ASAP_SILENTLY,
            DISCONNECT_ON_NO_ACK,
            REQUESTED_CONNECTION,
            HANDLING_CONNECTION_REQUEST,
            UNVERIFIED_SENDER,
            CONNECTED
        } connectMode;    // +0x1222
    };
    static_assert(offsetof(RemoteSystemStruct, isActive) == 0x0);
    static_assert(offsetof(RemoteSystemStruct, systemAddress) == 0x4);
    static_assert(offsetof(RemoteSystemStruct, myExternalSystemAddress) == 0x10);
    static_assert(offsetof(RemoteSystemStruct, theirInternalSystemAddress) == 0x1C);
    static_assert(offsetof(RemoteSystemStruct, reliabilityLayer) == 0x110);
    static_assert(offsetof(RemoteSystemStruct, weInitiatedTheConnection) == 0x1188);
    static_assert(offsetof(RemoteSystemStruct, pingAndClockDifferential) == 0x1190);
    static_assert(offsetof(RemoteSystemStruct, pingAndClockDifferentialWriteIndex) == 0x11E0);
    static_assert(offsetof(RemoteSystemStruct, lowestPing) == 0x11E8);
    static_assert(offsetof(RemoteSystemStruct, nextPingTime) == 0x11F0);
    static_assert(offsetof(RemoteSystemStruct, lastReliableSend) == 0x11F8);
    static_assert(offsetof(RemoteSystemStruct, connectionTime) == 0x1200);
    static_assert(offsetof(RemoteSystemStruct, guid) == 0x1208);
    static_assert(offsetof(RemoteSystemStruct, MTUSize) == 0x1218);
    static_assert(offsetof(RemoteSystemStruct, rakNetSocket) == 0x121C);
    static_assert(offsetof(RemoteSystemStruct, remoteSystemIndex) == 0x1220);
    static_assert(offsetof(RemoteSystemStruct, connectMode) == 0x1222);
    static_assert(sizeof(RemoteSystemStruct) == 0x1228);

    struct BufferedCommandStruct
    {
        size_t                          numberOfBitsToSend;
        PacketPriority                  priority;
        PacketReliability               reliability;
        char                            orderingChannel;
        AddressOrGUID                   systemIdentifier;
        bool                            broadcast;
        RemoteSystemStruct::ConnectMode connectionMode;
        u64                             networkID;
        bool                            blockingCommand;
        char                           *data;
        bool                            haveRakNetCloseSocket;
        u32                             connectionSocketIndex;
        u16                             remotePortRakNetWasStartedOn_PS3;
        u32                             extraSocketOptions;
        RNS2_3DS                       *socket;
        u16                             port;
        u32                             receipt;

        enum {
            BCS_SEND,
            BCS_CLOSE_CONNECTION,
            BCS_GET_SOCKET,
            BCS_CHANGE_SYSTEM_ADDRESS,
            BCS_DO_NOTHING
        } command;
    };

    struct RequestedConnectionStruct
    {
        SystemAddress systemAddress;
        Time          nextRequestTime;
    };

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\raknet\\RakPeer.cpp
    class RakPeer : public RakPeerInterface, public RNS2_3DS_EventHandler
    {
        USE_GAME_ALLOCATOR
    public:
        // FUN_0x61BF6C
        RakPeer();

        // FUN_0x61C310
        // +0x0
        ~RakPeer() override;

        StartupResult           Startup(int maxConnections, SocketDescriptor *socketDescriptors, int socketDescriptorCount, int threadPriority) override;
        void                    SetMaximumIncomingConnections(int set) override;
        int                     GetMaximumIncomingConnections() override;
        ConnectionAttemptResult Connect(const char *host, u16 remotePort, const char *passwordData, int passwordDataLength, PublicKey *publicKey, u32 connectionSocketIndex, u32 sendConnectionAttemptCount, u32 timeBetweenSendConnectionAttemptsMS, TimeMS timeoutTime) override;
        void                    Shutdown(int blockDuration, u8 orderingChannel, PacketPriority disconnectionNotificationPriority) override;
        bool                    IsActive() override;
        int                     IncrementNextSendReceipt() override;
        u32                     Send(const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, const AddressOrGUID systemIdentifier, bool broadcast, u32 forceReceiptNumber) override;
        void                    SendLoopback(const char *data, size_t length) override;
        u32                     Send(const BitStream &bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, AddressOrGUID systemIdentifier, bool broadcast, int forceReceiptNumber) override;
        Packet                 *Receive() override;
        void                    DeallocatePacket(Packet *packet) override;
        void                    CloseConnection(const AddressOrGUID target, bool sendDisconnectionNotification, char orderingChannel, int disconnectionNotificationPriority) override;
        ConnectionState         GetConnectionState(const AddressOrGUID systemIdentifier) override;
        int                     GetIndexFromSystemAddress(const SystemAddress target) override;

        // RNS2_3DS_EventHandler vtable

        void                 DeallocRNS2_3DS_RecvStruct(RNS2_3DS_RecvStruct *rs, const char *file, unsigned int line) override;
        RNS2_3DS_RecvStruct *AllocRNS2_3DS_RecvStruct(const char *file, unsigned int line) override;
        void                 OnRNS2_3DS_Recv(RNS2_3DS_RecvStruct *rs) override;

    private:
        u32                     GetRakNetSocketFromUserConnectionSocketIndex(u32 userIndex) const;
        ConnectionAttemptResult SendConnectionRequest(const char *host, u16 remotePort, const char *passwordData, int passwordDataLength, PublicKey *publicKey, u32 connectionSocketIndex, u32 extraData, u32 sendConnectionAttemptCount, u32 timeBetweenSendConnectionAttemptsMS, TimeMS timeoutTime);

        int GetIndexFromSystemAddress(const SystemAddress systemAddress, bool calledFromNetworkThread);
        int GetIndexFromGuid(const RakNetGUID guid);

        SystemAddress       GetLoopbackAddress() const;
        Packet             *AllocatePacket(size_t length, const char *file, unsigned int line);
        void                SendBuffered(const char *data, size_t numberOfBitsToSend, PacketPriority priority, PacketReliability reliability, char orderingChannel, const AddressOrGUID systemIdentifier, bool broadcast, RemoteSystemStruct::ConnectMode connectionMode, u32 receipt);
        bool                IsLoopbackAddress(const AddressOrGUID &systemIdentifier, bool matchPort) const;
        u32                 GetRemoteSystemIndex(const SystemAddress &sa) const;
        RemoteSystemStruct *GetRemoteSystemFromSystemAddress(const SystemAddress systemAddress, bool calledFromNetworkThread, bool onlyActive) const;
        Time                GetBestClockDifferential(const SystemAddress &systemAddress) const;
        void                ShiftIncomingTimestamp(char *data, const SystemAddress &systemAddress) const;
        void                CallPluginCallbacks(DataStructures::List<PluginInterface2 *> &pluginList, Packet *packet);
        void                PushBufferedPacket(RNS2_3DS_RecvStruct *rs);

    private:
        // 0x9DACB8
        // 0x9DADF4

        char                                                             endThreads;    // +0x8
        bool                                                             isMainLoopThreadActive;    // +0x9
        nn::os::Thread                                                  *thread;    // +0xC
        char                                                             occasionalPing;    // +0x10
        int                                                              maximumNumberOfPeers;    // +0x14
        int                                                              maximumIncomingConnections;    // +0x18
        BitStream                                                        offlinePingResponse;    // +0x1C
        char                                                             incomingPassword[256];    // +0x130
        char                                                             incomingPasswordLength;    // +0x230
        RemoteSystemStruct                                              *remoteSystemList;    // +0x234
        RemoteSystemStruct                                             **activeSystemList;    // +0x238
        int                                                              activeSystemListSize;    // +0x23C
        RemoteSystemIndex                                              **remoteSystemLookup;    // +0x240
        DataStructures::MemoryPool<RemoteSystemIndex>                    remoteSystemIndexPool;    // +0x244
        SimpleMutex                                                      rakPeerMutexes[2];    // +0x258
        bool                                                             updateCycleIsRunning;    // +0x270
        int                                                              bytesSentPerSecond;    // +0x274
        int                                                              bytesReceivedPerSecond;    // +0x278
        int                                                              validationInteger;    // +0x27C
        SimpleMutex                                                      incomingQueueMutex;    // +0x280
        SimpleMutex                                                      banListMutex;    // +0x28C
        DataStructures::List<void *>                                     banList;    // +0x298
        DataStructures::List<PluginInterface2 *>                         pluginListTS;    // +0x2A4
        DataStructures::List<PluginInterface2 *>                         pluginListNTS;    // +0x2B0
        DataStructures::Queue<RequestedConnectionStruct *>               requestedConnectionQueue;    // +0x2BC
        SimpleMutex                                                      requestedConnectionQueueMutex;    // +0x2CC
        DataStructures::ThreadsafeAllocatingQueue<BufferedCommandStruct> bufferedCommands;    // +0x2D8
        DataStructures::Queue<RNS2_3DS_RecvStruct *>                     bufferedPacketsFreePool;    // +0x314
        SimpleMutex                                                      bufferedPacketsFreePoolMutex;    // +0x324
        DataStructures::Queue<RNS2_3DS_RecvStruct *>                     bufferedPacketsQueue;    // +0x330
        SimpleMutex                                                      bufferedPacketsQueueMutex;    // +0x340
        DataStructures::ThreadsafeAllocatingQueue<SocketQueryOutput>     socketQueryOutput;    // +0x34C
        SimpleMutex                                                      securityExceptionMutex;    // +0x388
        int                                                              defaultMTUSize;    // +0x394
        char                                                             trackFrequencyTable;    // +0x398
        DataStructures::List<RNS2_3DS *>                                 socketList;    // +0x39C
        int                                                              m0x3A8;    // +0x3A8
        SystemAddress                                                    replyFromTargetPlayer;    // +0x3AC
        char                                                             replyFromTargetBroadcast;    // +0x3B8
        int                                                              defaultTimeoutTime;    // +0x3BC
        RakNetGUID                                                       myGuid;    // +0x3C0
        int                                                              maxOutgoingBPS;    // +0x3D0
        char                                                             allowConnectionResponseIPMigration;    // +0x3D4
        SystemAddress                                                    firstExternalID;    // +0x3D8
        int                                                              splitMessageProgressInterval;    // +0x3E4
        int                                                              unreliableTimeout;    // +0x3E8
        bool (*incomingDatagramEventHandler)(RNS2_3DS_RecvStruct *);    // +0x3EC
        DataStructures::List<void *>       securityExceptionList;    // +0x3F0
        SystemAddress                      ipList[21];    // +0x3FC
        NetworkAdapter                     adapterList[11];    // +0x4F8
        char                               allowInternalRouting;    // +0x1050
        int                                m0x1054;
        int                                m0x1058;
        SignaledEvent                      quitAndDataEvents;    // +0x105C
        int                                m0x106C;
        int                                m0x1070;
        int                                m0x1074;
        int                                m0x1078;
        int                                m0x107C;
        int                                m0x1080;
        int                                m0x1084;
        SimpleMutex                        packetAllocationPoolMutex;    // +0x1088
        DataStructures::MemoryPool<Packet> packetAllocationPool;    // +0x1094
        SimpleMutex                        packetReturnMutex;    // +0x10A8
        DataStructures::Queue<Packet *>    packetReturnQueue;    // +0x10B4
        SimpleMutex                        sendReceiptSerialMutex;    // +0x10C4
        int                                sendReceiptSerial;    // +0x10D0
        //...
    };

    // constexpr int s = offsetof(RakPeer, m0x3A8);
}    // namespace MC3DSPluginFramework::RakNet