#include "RakNetSocket2_3DS.hpp"
#include "GetTime.hpp"
#include "RakSleep.hpp"
#include "SocketLayer_3DS.hpp"

namespace MC3DSPluginFramework::RakNet
{
    // FUN_0x61C620
    void RNS2_3DS_ThreadEntry(void *param)
    {
        reinterpret_cast<RNS2_3DS *>(param)->RecvFromLoopInt();
        "RecvFromLoop is exiting.";
    }

    // FUN_0x61C650
    int RNS2_3DS::RecvFromLoopInt()
    {
        isRecvFromLoopThreadActive.Increment();

        while (!endThreads)
        {
            RNS2_3DS_EventHandler *event_handler = binding.eventHandler;
            RNS2_3DS_RecvStruct   *rs            = event_handler->AllocRNS2_3DS_RecvStruct(__FILE__, __LINE__);

            if (rs)
            {
                rs->socket          = this;
                size_t receivedSize = 0;

                if (m0x3C == 2)
                {
                    SocketLayer_3DS *socket_layer = SocketLayer_3DS::GetInstance();
                    while (true)
                    {
                        int result = socket_layer->ReceiveFrom(rs, MAXIMUM_MTU_SIZE, &receivedSize);
                        if (!(result == 1 && !receivedSize && !rs->socket->endThreads))
                            break;

                        RakSleep(10);
                    }
                }

                rs->bytesRead = receivedSize;
                rs->timeRead  = GetTimeUS();

                SystemAddress addr("10.0.0.1", 14);
                rs->systemAddress = addr;

                if (rs->bytesRead < 1)
                {
                    RakSleep(1);
                    event_handler->DeallocRNS2_3DS_RecvStruct(rs, __FILE__, __LINE__);
                }
                else
                {
                    event_handler->OnRNS2_3DS_Recv(rs);
                }
            }
        }

        isRecvFromLoopThreadActive.Decrement();
        return 0;
    }

    // FUN_0x61CA8C
    // +0x8
    int RNS2_3DS::Send(RNS2_SendParameters *params)
    {
        if (m0x3C == 2)
            return RakNet::SocketLayer_3DS::GetInstance()->Send(params->data, params->length);

        return -1;
    }
}    // namespace MC3DSPluginFramework::RakNet