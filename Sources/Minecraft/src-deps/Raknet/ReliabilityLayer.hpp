#pragma once

#include "CCRakNetSlidingWindow.hpp"
#include "DataStructures/DS_Heap.hpp"
#include "DataStructures/DS_List.hpp"
#include "DataStructures/DS_MemoryPool.hpp"
#include "DataStructures/DS_OrderedList.hpp"
#include "DataStructures/DS_Queue.hpp"
#include "DataStructures/DS_RangeList.hpp"
#include "InternalPacket.hpp"
#include "RakNetStatistics.hpp"
#include "RakNetTypes.hpp"

namespace MC3DSPluginFramework::RakNet
{
    typedef uint24_t DatagramSequenceNumberType;
    typedef u64      CCTimeType;

    typedef u64 reliabilityHeapWeightType;

    struct BPSTracker
    {
    public:
    private:
        struct TimeAndValue2
        {
            u64        value1;
            CCTimeType time;
        };

        u64                                  total1, lastSec1;
        DataStructures::Queue<TimeAndValue2> dataQueue;
    };

    struct ReliabilityLayer
    {
        struct MessageNumberNode
        {
            DatagramSequenceNumberType messageNumber;
            MessageNumberNode         *next;
        };

        struct DatagramHistoryNode
        {
            DatagramHistoryNode() {}
            DatagramHistoryNode(MessageNumberNode *_head, CCTimeType ts) :
                head(_head), timeSent(ts)
            {
            }
            MessageNumberNode *head;
            CCTimeType         timeSent;
        };

        struct UnreliableWithAckReceiptNode
        {
            UnreliableWithAckReceiptNode()
            {
            }

            UnreliableWithAckReceiptNode(DatagramSequenceNumberType _datagramNumber, uint32_t _sendReceiptSerial, RakNet::TimeUS _nextActionTime) :
                datagramNumber(_datagramNumber), sendReceiptSerial(_sendReceiptSerial), nextActionTime(_nextActionTime)
            {
            }

            DatagramSequenceNumberType datagramNumber;
            u32                        sendReceiptSerial;
            TimeUS                     nextActionTime;
        };

        // FUN_0x610124
        ReliabilityLayer();

        // FUN_0x60AD80
        void InitializeVariables();

        DataStructures::Queue<InternalPacket *>                                  outputQueue;    // +0x0
        int                                                                      splitMessageProgressInterval;    // +0x10
        CCTimeType                                                               unreliableTimeout;    // +0x18
        DataStructures::Queue<InternalPacket *>                                  datagramHistory;    // +0x20
        DataStructures::MemoryPool<MessageNumberNode>                            datagramHistoryMessagePool;    // +0x30
        DataStructures::List<UnreliableWithAckReceiptNode>                       unreliableWithAckReceiptHistory;    // +0x44
        int                                                                      datagramHistoryPopCount;    // +0x50
        DataStructures::MemoryPool<InternalPacket>                               internalPacketPool;    // +0x54
        InternalPacket                                                          *resendBuffer[512];    // +0x68
        InternalPacket                                                          *resendLinkedListHead;    // +0x868
        InternalPacket                                                          *unreliableLinkedListHead;    // +0x86C
        TimeMS                                                                   timeLastDatagramArrived;    // +0x870
        DataStructures::Heap<reliabilityHeapWeightType, InternalPacket *, false> outgoingPacketBuffer;    // +0x874
        uint64_t                                                                 outgoingPacketBufferNextWeights[4];    // +0x888
        DataStructures::OrderedList<SplitPacketIdType, void *, nullptr>          splitPacketChannelList;    // +0x8A8
        MessageNumberType                                                        sendReliableMessageNumberIndex;    // +0x8B4
        MessageNumberType                                                        internalOrderIndex;    // +0x8B8
        bool                                                                     deadConnection;    // +0x8BC
        bool                                                                     cheater;    // +0x8BD
        SplitPacketIdType                                                        splitPacketId;    // +0x8BE (DAT_0060afb0 を要確認)
        TimeMS                                                                   timeoutTime;    // +0x8C0
        RakNetStatistics                                                         statistics;    // +0x8C8 (0xE0)
        OrderingIndexType                                                        orderedWriteIndex[32];    // +0x9A8
        OrderingIndexType                                                        sequencedWriteIndex[32];    // +0xA28
        OrderingIndexType                                                        orderedReadIndex[32];    // +0xAA8
        OrderingIndexType                                                        highestSequencedReadIndex[32];    // +0xB28
        DataStructures::Heap<reliabilityHeapWeightType, InternalPacket *, false> orderingHeaps[32];    // +0xBA8
        OrderingIndexType                                                        heapIndexOffsets[32];    // +0xDA8
        DataStructures::Queue<bool>                                              hasReceivedPacketQueue;    // +0xE28
        DatagramSequenceNumberType                                               receivedPacketsBaseIndex;    // +0xE38
        bool                                                                     resetReceivedPackets;    // +0xE3C
        CCTimeType                                                               lastUpdateTime;    // +0xE40
        CCTimeType                                                               timeBetweenPackets;    // +0xE48
        CCTimeType                                                               nextSendTime;    // +0xE50
        CCTimeType                                                               ackPingSum;    // +0xE58
        u8                                                                       ackPingIndex;    // +0xE60
        RemoteSystemTimeType                                                     remoteSystemTime;    // +0xE68
        CCTimeType                                                               nextAllowedThroughputSample;    // +0xE70
        bool                                                                     bandwidthExceededStatistic;    // +0xE78
        s64                                                                      throughputCapCountdown;    // +0xE80
        int                                                                      receivePacketCount;    // +0xE88
        CCTimeType                                                               elapsedTimeSinceLastUpdate;    // +0xE90
        CCTimeType                                                               nextAckTimeToSend;    // +0xE98
        CCRakNetSlidingWindow                                                    congestionManager;    // +0xEA0
        u32                                                                      unacknowledgedBytes;    // +0xEF0
        DataStructures::List<InternalPacket *>                                   packetsToSendThisUpdate;    // +0xEF4
        DataStructures::List<bool>                                               packetsToDeallocThisUpdate;    // +0xF00
        DataStructures::List<u32>                                                packetsToSendThisUpdateDatagramBoundaries;    // +0xF0C
        DataStructures::List<bool>                                               datagramsToSendThisUpdateIsPair;    // +0xF18
        DataStructures::List<u32>                                                datagramSizesInBytes;    // +0xF24
        BitSize_t                                                                datagramSizeSoFar;    // +0xF30
        BitSize_t                                                                allDatagramSizesSoFar;    // +0xF34
        double                                                                   totalUserDataBytesAcked;    // +0xF38
        CCTimeType                                                               timeOfLastContinualSend;    // +0xF40
        CCTimeType                                                               timeToNextUnreliableCull;    // +0xF48
        DataStructures::RangeList<DatagramSequenceNumberType>                    incomingAcks;    // +0xF50
        int                                                                      countdownToNextPacketPair;    // +0xF5C (初期値15)
        DataStructures::RangeList<DatagramSequenceNumberType>                    acknowlegements;    // +0xF60
        DataStructures::RangeList<DatagramSequenceNumberType>                    NAKs;    // +0xF6C
        bool                                                                     remoteSystemNeedsBAndAS;    // +0xF78
        DataStructures::MemoryPool<InternalPacketRefCountedData>                 refCountedDataPool;    // +0xF7C
        BPSTracker                                                               bpsMetrics[7];    // +0xF90 (各0x20)
        CCTimeType                                                               lastBpsClear;    // +0x1070
    };

    static_assert(offsetof(ReliabilityLayer, outputQueue) == 0x0);
    static_assert(offsetof(ReliabilityLayer, splitMessageProgressInterval) == 0x10);
    static_assert(offsetof(ReliabilityLayer, unreliableTimeout) == 0x18);
    static_assert(offsetof(ReliabilityLayer, datagramHistory) == 0x20);
    static_assert(offsetof(ReliabilityLayer, datagramHistoryMessagePool) == 0x30);
    static_assert(offsetof(ReliabilityLayer, unreliableWithAckReceiptHistory) == 0x44);
    static_assert(offsetof(ReliabilityLayer, datagramHistoryPopCount) == 0x50);
    static_assert(offsetof(ReliabilityLayer, internalPacketPool) == 0x54);
    static_assert(offsetof(ReliabilityLayer, resendBuffer) == 0x68);
    static_assert(offsetof(ReliabilityLayer, resendLinkedListHead) == 0x868);
    static_assert(offsetof(ReliabilityLayer, unreliableLinkedListHead) == 0x86C);
    static_assert(offsetof(ReliabilityLayer, timeLastDatagramArrived) == 0x870);
    static_assert(offsetof(ReliabilityLayer, outgoingPacketBuffer) == 0x874);
    static_assert(offsetof(ReliabilityLayer, outgoingPacketBufferNextWeights) == 0x888);
    static_assert(offsetof(ReliabilityLayer, splitPacketChannelList) == 0x8A8);
    static_assert(offsetof(ReliabilityLayer, sendReliableMessageNumberIndex) == 0x8B4);
    static_assert(offsetof(ReliabilityLayer, internalOrderIndex) == 0x8B8);
    static_assert(offsetof(ReliabilityLayer, deadConnection) == 0x8BC);
    static_assert(offsetof(ReliabilityLayer, cheater) == 0x8BD);
    static_assert(offsetof(ReliabilityLayer, splitPacketId) == 0x8BE);
    static_assert(offsetof(ReliabilityLayer, timeoutTime) == 0x8C0);
    static_assert(offsetof(ReliabilityLayer, statistics) == 0x8C8);
    static_assert(offsetof(ReliabilityLayer, orderedWriteIndex) == 0x9A8);
    static_assert(offsetof(ReliabilityLayer, sequencedWriteIndex) == 0xA28);
    static_assert(offsetof(ReliabilityLayer, orderedReadIndex) == 0xAA8);
    static_assert(offsetof(ReliabilityLayer, highestSequencedReadIndex) == 0xB28);
    static_assert(offsetof(ReliabilityLayer, orderingHeaps) == 0xBA8);
    static_assert(offsetof(ReliabilityLayer, heapIndexOffsets) == 0xDA8);
    static_assert(offsetof(ReliabilityLayer, hasReceivedPacketQueue) == 0xE28);
    static_assert(offsetof(ReliabilityLayer, receivedPacketsBaseIndex) == 0xE38);
    static_assert(offsetof(ReliabilityLayer, resetReceivedPackets) == 0xE3C);
    static_assert(offsetof(ReliabilityLayer, lastUpdateTime) == 0xE40);
    static_assert(offsetof(ReliabilityLayer, timeBetweenPackets) == 0xE48);
    static_assert(offsetof(ReliabilityLayer, nextSendTime) == 0xE50);
    static_assert(offsetof(ReliabilityLayer, ackPingSum) == 0xE58);
    static_assert(offsetof(ReliabilityLayer, ackPingIndex) == 0xE60);
    static_assert(offsetof(ReliabilityLayer, remoteSystemTime) == 0xE68);
    static_assert(offsetof(ReliabilityLayer, nextAllowedThroughputSample) == 0xE70);
    static_assert(offsetof(ReliabilityLayer, bandwidthExceededStatistic) == 0xE78);
    static_assert(offsetof(ReliabilityLayer, throughputCapCountdown) == 0xE80);
    static_assert(offsetof(ReliabilityLayer, receivePacketCount) == 0xE88);
    static_assert(offsetof(ReliabilityLayer, elapsedTimeSinceLastUpdate) == 0xE90);
    static_assert(offsetof(ReliabilityLayer, nextAckTimeToSend) == 0xE98);
    static_assert(offsetof(ReliabilityLayer, congestionManager) == 0xEA0);
    static_assert(offsetof(ReliabilityLayer, unacknowledgedBytes) == 0xEF0);
    static_assert(offsetof(ReliabilityLayer, packetsToSendThisUpdate) == 0xEF4);
    static_assert(offsetof(ReliabilityLayer, packetsToDeallocThisUpdate) == 0xF00);
    static_assert(offsetof(ReliabilityLayer, packetsToSendThisUpdateDatagramBoundaries) == 0xF0C);
    static_assert(offsetof(ReliabilityLayer, datagramsToSendThisUpdateIsPair) == 0xF18);
    static_assert(offsetof(ReliabilityLayer, datagramSizesInBytes) == 0xF24);
    static_assert(offsetof(ReliabilityLayer, datagramSizeSoFar) == 0xF30);
    static_assert(offsetof(ReliabilityLayer, allDatagramSizesSoFar) == 0xF34);
    static_assert(offsetof(ReliabilityLayer, totalUserDataBytesAcked) == 0xF38);
    static_assert(offsetof(ReliabilityLayer, timeOfLastContinualSend) == 0xF40);
    static_assert(offsetof(ReliabilityLayer, timeToNextUnreliableCull) == 0xF48);
    static_assert(offsetof(ReliabilityLayer, incomingAcks) == 0xF50);
    static_assert(offsetof(ReliabilityLayer, countdownToNextPacketPair) == 0xF5C);
    static_assert(offsetof(ReliabilityLayer, acknowlegements) == 0xF60);
    static_assert(offsetof(ReliabilityLayer, NAKs) == 0xF6C);
    static_assert(offsetof(ReliabilityLayer, remoteSystemNeedsBAndAS) == 0xF78);
    static_assert(offsetof(ReliabilityLayer, refCountedDataPool) == 0xF7C);
    static_assert(offsetof(ReliabilityLayer, bpsMetrics) == 0xF90);
    static_assert(offsetof(ReliabilityLayer, lastBpsClear) == 0x1070);
    static_assert(sizeof(ReliabilityLayer) == 0x1078);
}    // namespace MC3DSPluginFramework::RakNet