#include "RakPeer.hpp"
#include "Minecraft/gstd/gstd_cstring.hpp"

namespace MC3DSPluginFramework::RakNet
{
    // FUN_0x61B2C0
    // +0x8
    StartupResult RakPeer::Startup(int maxConnections, SocketDescriptor *socketDescriptors, int socketDescriptorCount, int threadPriority)
    {
        return reinterpret_cast<StartupResult (*)(RakPeer *, int, SocketDescriptor *, int, int)>(0x61B2C0)(this, maxConnections, socketDescriptors, socketDescriptorCount, threadPriority);
    }

    // FUN_0x61A634
    // +0xC
    void RakPeer::SetMaximumIncomingConnections(int set)
    {
        maximumIncomingConnections = set;
    }

    // FUN_0x729480
    // +0x10
    int RakPeer::GetMaximumIncomingConnections()
    {
        return maximumIncomingConnections;
    }

    // FUN_0x61AE64
    // +0x18
    ConnectionAttemptResult RakPeer::Connect(const char *host, u16 remotePort, const char *passwordData, int passwordDataLength, PublicKey *publicKey, u32 connectionSocketIndex, u32 sendConnectionAttemptCount, u32 timeBetweenSendConnectionAttemptsMS, TimeMS timeoutTime)
    {
        if (!host || endThreads || socketList.Size() <= connectionSocketIndex)
            return ConnectionAttemptResult::INVALID_PARAMETER;

        connectionSocketIndex = GetRakNetSocketFromUserConnectionSocketIndex(connectionSocketIndex);

        if (passwordDataLength > 255)
            passwordDataLength = 255;

        if (!passwordData)
            passwordDataLength = 0;

        return SendConnectionRequest(host, remotePort, passwordData, passwordDataLength, publicKey, connectionSocketIndex, 0, sendConnectionAttemptCount, timeBetweenSendConnectionAttemptsMS, timeoutTime);
    }

    // FUN_0x61BA38
    // +0x1C
    void RakPeer::Shutdown(int blockDuration, u8 orderingChannel, PacketPriority disconnectionNotificationPriority)
    {
    }

    // FUN_0x7295B4
    // +0x20
    bool RakPeer::IsActive()
    {
        return !endThreads;
    }

    // FUN_0x61A0B0
    // +0x24
    int RakPeer::IncrementNextSendReceipt()
    {
        sendReceiptSerialMutex.Lock();

        int old = sendReceiptSerial++;
        if (sendReceiptSerial == 0)
            sendReceiptSerial = 1;

        sendReceiptSerialMutex.Unlock();

        return old;
    }

    // FUN_0x61ACB4
    // +0x28
    u32 RakPeer::Send(const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, const AddressOrGUID systemIdentifier, bool broadcast, u32 forceReceiptNumber)
    {
        if (data == 0 || length < 0)
            return 0;
        if (remoteSystemList == 0 || endThreads)
            return 0;
        if (!broadcast && systemIdentifier.IsUndefined())
            return 0;

        u32 receipt = forceReceiptNumber != 0 ? forceReceiptNumber : IncrementNextSendReceipt();

        if (!broadcast && IsLoopbackAddress(systemIdentifier, true))
        {
            SendLoopback(data, length);

            if (reliability >= UNRELIABLE_WITH_ACK_RECEIPT)
            {
                char buff[5];
                buff[0] = 14;
                sendReceiptSerialMutex.Lock();
                gstd::memcpy(buff + 1, &sendReceiptSerial, 4);
                sendReceiptSerialMutex.Unlock();
                SendLoopback(buff, 5);
            }
            return receipt;
        }

        SendBuffered(data, length * 8, priority, reliability, orderingChannel, systemIdentifier, broadcast, RemoteSystemStruct::NO_ACTION, receipt);
        return receipt;
    }

    // FUN_0x614E78
    // +0x2C
    void RakPeer::SendLoopback(const char *data, size_t length)
    {
        if (!data || length < 0)
            return;

        Packet *packet = AllocatePacket(length, __FILE__, __LINE__);

        gstd::memcpy(packet->data, data, length);
        packet->systemAddress = GetLoopbackAddress();
        packet->guid          = myGuid;

        // +0xE8
        // PushBackPacket(packet, false);
    }

    // FUN_0x61AB00
    // +0x30
    u32 RakPeer::Send(const BitStream &bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, AddressOrGUID systemIdentifier, bool broadcast, int forceReceiptNumber)
    {
        if (bitStream.GetNumberOfBytesUsed() == 0)
            return 0;
        if (remoteSystemList == 0 || endThreads)
            return 0;
        if (!broadcast && systemIdentifier.IsUndefined())
            return 0;

        u32 receipt = forceReceiptNumber ? forceReceiptNumber : IncrementNextSendReceipt();

        if (!broadcast && IsLoopbackAddress(systemIdentifier, true))
        {
            SendLoopback(bitStream.GetData(), bitStream.GetNumberOfBytesUsed());

            if (reliability >= UNRELIABLE_WITH_ACK_RECEIPT)
            {
                char buff[5];
                buff[0] = 14;
                sendReceiptSerialMutex.Lock();
                memcpy(buff + 1, &sendReceiptSerial, 4);
                sendReceiptSerialMutex.Unlock();
                SendLoopback(buff, 5);
            }

            return receipt;
        }

        SendBuffered(bitStream.GetData(), bitStream.GetNumberOfBitsUsed(), priority, reliability, orderingChannel, systemIdentifier, broadcast, RemoteSystemStruct::NO_ACTION, receipt);
        return receipt;
    }

    // FUN_0x61AF4C
    // +0x34
    Packet *RakPeer::Receive()
    {
        if (!IsActive())
            return nullptr;

        for (int i = 0; i < pluginListTS.Size(); ++i)
            pluginListTS[i]->Update();

        for (int i = 0; i < pluginListNTS.Size(); ++i)
            pluginListNTS[i]->Update();

        Packet *packet;
        do
        {
            packetReturnMutex.Lock();
            packet = packetReturnQueue.IsEmpty() ? nullptr : packetReturnQueue.Pop();
            packetReturnMutex.Unlock();

            if (!packet)
                return nullptr;

            if (packet->length >= 1 + sizeof(Time) && packet->data[0] == 27)
                ShiftIncomingTimestamp(packet->data + 1, packet->systemAddress);

            CallPluginCallbacks(pluginListTS, packet);
            CallPluginCallbacks(pluginListNTS, packet);

            for (int i = 0; i < pluginListTS.Size(); ++i)
            {
                PluginReceiveResult r = pluginListTS[i]->OnReceive(packet);

                if (r == RR_STOP_PROCESSING_AND_DEALLOCATE)
                {
                    DeallocatePacket(packet);
                    packet = nullptr;
                    break;
                }
                if (r == RR_STOP_PROCESSING)
                {
                    packet = nullptr;
                    break;
                }
            }

            for (int i = 0; i < pluginListNTS.Size(); ++i)
            {
                PluginReceiveResult r = pluginListNTS[i]->OnReceive(packet);

                if (r == RR_STOP_PROCESSING_AND_DEALLOCATE)
                {
                    DeallocatePacket(packet);
                    packet = nullptr;
                    break;
                }
                if (r == RR_STOP_PROCESSING)
                {
                    packet = nullptr;
                    break;
                }
            }
        } while (!packet);

        return packet;
    }

    // FUN_0x61865C
    // +0x38
    void RakPeer::DeallocatePacket(Packet *packet)
    {
        if (!packet)
            return;

        if (!packet->deleteData)
            rakFree(packet, __FILE__, __LINE__);

        rakFree(packet->data, __FILE__, __LINE__);
        packet->~Packet();
        packetAllocationPoolMutex.Lock();
        packetAllocationPool.Release(packet, __FILE__, __LINE__);
        packetAllocationPoolMutex.Unlock();
    }

    // FUN_0x6183B0
    // +0x40
    void RakPeer::CloseConnection(const AddressOrGUID target, bool sendDisconnectionNotification, char orderingChannel, int disconnectionNotificationPriority)
    {
        // todo
    }

    // FUN_0x618A2C
    // +0x44
    ConnectionState RakPeer::GetConnectionState(const AddressOrGUID systemIdentifier)
    {
        if (systemIdentifier.systemAddress != UNASSIGNED_SYSTEM_ADDRESS)
        {
            requestedConnectionQueueMutex.Lock();

            for (int i = 0; i < requestedConnectionQueue.Size(); i++)
            {
                if (requestedConnectionQueue[i]->systemAddress == systemIdentifier.systemAddress)
                {
                    requestedConnectionQueueMutex.Unlock();
                    return IS_PENDING;
                }
            }

            requestedConnectionQueueMutex.Unlock();
        }

        int index = (systemIdentifier.systemAddress != UNASSIGNED_SYSTEM_ADDRESS)
            ? GetIndexFromSystemAddress(systemIdentifier.systemAddress, false)
            : GetIndexFromGuid(systemIdentifier.rakNetGuid);

        if (index == -1)
            return IS_NOT_CONNECTED;

        if (remoteSystemList[index].isActive == false)
            return IS_DISCONNECTED;

        switch (remoteSystemList[index].connectMode)
        {
            case RemoteSystemStruct::DISCONNECT_ASAP:
            case RemoteSystemStruct::DISCONNECT_ON_NO_ACK:
                return IS_DISCONNECTING;
            case RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY:
                return IS_SILENTLY_DISCONNECTING;
            case RemoteSystemStruct::REQUESTED_CONNECTION:
            case RemoteSystemStruct::HANDLING_CONNECTION_REQUEST:
            case RemoteSystemStruct::UNVERIFIED_SENDER:
                return IS_CONNECTING;
            case RemoteSystemStruct::CONNECTED:
                return IS_CONNECTED;
            default:
                return IS_NOT_CONNECTED;
        }
    }

    // FUN_0x72931C
    // +0x48
    int RakPeer::GetIndexFromSystemAddress(const SystemAddress target)
    {
        return GetIndexFromSystemAddress(target, false);
    }

    // FUN_0x619658
    // +0x128
    void RakPeer::DeallocRNS2_3DS_RecvStruct(RNS2_3DS_RecvStruct *rs, const char *file, unsigned int line)
    {
        bufferedPacketsFreePoolMutex.Lock();
        bufferedPacketsFreePool.Push(rs, file, line);
        bufferedPacketsFreePoolMutex.Unlock();
    }

    // +0x12C
    RNS2_3DS_RecvStruct *RakPeer::AllocRNS2_3DS_RecvStruct(const char *file, unsigned int line)
    {
        bufferedPacketsFreePoolMutex.Lock();
        if (bufferedPacketsFreePool.Size() > 0)
        {
            RNS2_3DS_RecvStruct *s = bufferedPacketsFreePool.Pop();
            bufferedPacketsFreePoolMutex.Unlock();
            return s;
        }

        bufferedPacketsFreePoolMutex.Unlock();
        return new (rakMalloc(sizeof(RNS2_3DS_RecvStruct), file, line)) RNS2_3DS_RecvStruct();
    }

    // +0x130
    void RakPeer::OnRNS2_3DS_Recv(RNS2_3DS_RecvStruct *rs)
    {
        if (incomingDatagramEventHandler && incomingDatagramEventHandler(rs))
            return;

        PushBufferedPacket(rs);
    }

    u32 RakPeer::GetRakNetSocketFromUserConnectionSocketIndex(u32 userIndex) const
    {
        for (u32 i = 0; i < socketList.Size(); i++)
            if (socketList[i]->userConnectionSocketIndex == userIndex)
                return i;

        return -1;
    }

    // FUN_0x619764
    ConnectionAttemptResult RakPeer::SendConnectionRequest(const char *host, u16 remotePort, const char *passwordData, int passwordDataLength, PublicKey *publicKey, u32 connectionSocketIndex, u32 extraData, u32 sendConnectionAttemptCount, u32 timeBetweenSendConnectionAttemptsMS, TimeMS timeoutTime)
    {
        using sig = ConnectionAttemptResult (*)(RakPeer *, const char *, u16, const char *, int, PublicKey *, u32, u32, u32, u32, TimeMS);
        return sig(0x619764)(this, host, remotePort, passwordData, passwordDataLength, publicKey, connectionSocketIndex, extraData, sendConnectionAttemptCount, timeBetweenSendConnectionAttemptsMS, timeoutTime);
    }

    // FUN_0x729330
    int RakPeer::GetIndexFromSystemAddress(const SystemAddress systemAddress, bool calledFromNetworkThread)
    {
        return reinterpret_cast<int (*)(RakPeer *, const SystemAddress, bool)>(0x729330)(this, systemAddress, calledFromNetworkThread);
    }

    int RakPeer::GetIndexFromGuid(const RakNetGUID guid)
    {
        return reinterpret_cast<int (*)(RakPeer *, const RakNetGUID)>(0x618840)(this, guid);
    }

    SystemAddress RakPeer::GetLoopbackAddress() const
    {
        return ipList[0];
    }

    // FUN_0x614884
    Packet *RakPeer::AllocatePacket(size_t length, const char *file, unsigned int line)
    {
        packetAllocationPoolMutex.Lock();
        Packet *p = packetAllocationPool.Allocate(file, line);
        packetAllocationPoolMutex.Unlock();

        p                      = new (static_cast<void *>(p)) Packet();
        p->data                = reinterpret_cast<char *>(rakMalloc(length, file, line));
        p->bitSize             = length << 3;
        p->length              = length;
        p->deleteData          = true;
        p->guid                = UNASSIGNED_RAKNET_GUID;
        p->wasGeneratedLocally = false;
        return p;
    }

    // FUN_0x614D14
    void RakPeer::SendBuffered(const char *data, size_t numberOfBitsToSend, PacketPriority priority, PacketReliability reliability, char orderingChannel, const AddressOrGUID systemIdentifier, bool broadcast, RemoteSystemStruct::ConnectMode connectionMode, uint32_t receipt)
    {
        BufferedCommandStruct *bcs = bufferedCommands.Allocate(__FILE__, __LINE__);

        bcs->data = reinterpret_cast<char *>(rakMalloc(numberOfBitsToSend + 7 >> 3, __FILE__, __LINE__));
        if (!bcs->data)
        {
            notifyOutOfMemory(__FILE__, __LINE__);
            bufferedCommands.Deallocate(bcs, __FILE__, __LINE__);
            return;
        }

        gstd::memcpy(bcs->data, data, numberOfBitsToSend + 7 >> 3);
        bcs->numberOfBitsToSend = numberOfBitsToSend;
        bcs->priority           = priority;
        bcs->reliability        = reliability;
        bcs->orderingChannel    = orderingChannel;
        bcs->systemIdentifier   = systemIdentifier;
        bcs->broadcast          = broadcast;
        bcs->connectionMode     = connectionMode;
        bcs->receipt            = receipt;
        bcs->command            = BufferedCommandStruct::BCS_SEND;
        bufferedCommands.Push(bcs);

        if (priority == IMMEDIATE_PRIORITY)
        {
            return;
        }
    }

    // FUN_0x728F14
    bool RakPeer::IsLoopbackAddress(const AddressOrGUID &systemIdentifier, bool matchPort) const
    {
        if (systemIdentifier.rakNetGuid != UNASSIGNED_RAKNET_GUID)
            return systemIdentifier.rakNetGuid == myGuid;

        for (int i = 0; i < 20 && ipList[i] != UNASSIGNED_SYSTEM_ADDRESS; ++i)
        {
            if (matchPort ? ipList[i] == systemIdentifier.systemAddress : ipList[i].EqualsExcludingPort(systemIdentifier.systemAddress))
                return true;
        }

        return matchPort ? systemIdentifier.systemAddress == firstExternalID : systemIdentifier.systemAddress.EqualsExcludingPort(firstExternalID);
    }

    // FUN_0x729000
    u32 RakPeer::GetRemoteSystemIndex(const SystemAddress &sa) const
    {
        u32 hash = sa.ToInteger() % (maximumNumberOfPeers * 8);    // 8

        for (RemoteSystemIndex *cur = remoteSystemLookup[hash]; cur; cur = cur->next)
        {
            if (remoteSystemList[cur->index].systemAddress == sa)
                return cur->index;
        }
        return -1;
    }

    // FUN_0x729488
    RemoteSystemStruct *RakPeer::GetRemoteSystemFromSystemAddress(const SystemAddress systemAddress, bool calledFromNetworkThread, bool onlyActive) const
    {
        if (systemAddress == UNASSIGNED_SYSTEM_ADDRESS)
            return nullptr;

        if (calledFromNetworkThread)
        {
            u32 index = GetRemoteSystemIndex(systemAddress);

            if (index != -1 && (!onlyActive || remoteSystemList[index].isActive))
                return &remoteSystemList[index];

            return nullptr;
        }

        u32 inactiveIndex = -1;
        for (int i = 0; i < maximumNumberOfPeers; ++i)
        {
            if (remoteSystemList[i].systemAddress == systemAddress)
            {
                if (remoteSystemList[i].isActive)
                    return &remoteSystemList[i];
                if (inactiveIndex == -1)
                    inactiveIndex = i;
            }
        }

        if (inactiveIndex != -1 && !onlyActive)
            return &remoteSystemList[inactiveIndex];

        return nullptr;
    }

    Time RakPeer::GetBestClockDifferential(const SystemAddress &systemAddress) const
    {
        RemoteSystemStruct *rs = GetRemoteSystemFromSystemAddress(systemAddress, true, true);

        if (!rs)
            return 0;

        int  lowestPing = 65535;
        Time diff       = 0;
        for (int i = 0; i < 5; ++i)
        {
            if (rs->pingAndClockDifferential[i].pingTime == 65535)
                break;
            if (rs->pingAndClockDifferential[i].pingTime < lowestPing)
            {
                diff       = rs->pingAndClockDifferential[i].clockDifferential;
                lowestPing = rs->pingAndClockDifferential[i].pingTime;
            }
        }
        return diff;
    }

    void RakPeer::ShiftIncomingTimestamp(char *data, const SystemAddress &systemAddress) const
    {
        BitStream bs(data, sizeof(Time), false);
        Time      t;
        bs.Read(t);
        t -= GetBestClockDifferential(systemAddress);
        bs.SetWriteOffset(0);
        bs.Write(t);
    }

    void RakPeer::CallPluginCallbacks(DataStructures::List<PluginInterface2 *> &pluginList, Packet *packet)
    {
        reinterpret_cast<void (*)(RakPeer *, DataStructures::List<PluginInterface2 *> &, Packet *)>(0x618D68)(this, pluginList, packet);
    }

    void RakPeer::PushBufferedPacket(RNS2_3DS_RecvStruct *rs)
    {
        bufferedPacketsQueueMutex.Lock();
        bufferedPacketsQueue.Push(rs, __FILE__, __LINE__);
        bufferedPacketsQueueMutex.Unlock();
    }

}    // namespace MC3DSPluginFramework::RakNet