#pragma once

#include "LocklessUint32_t.hpp"
#include "Minecraft/src-deps/3DS/nn/os/os_Thread.hpp"
#include "RakNetTypes.hpp"

namespace MC3DSPluginFramework::RakNet
{
    struct RNS2_3DS_RecvStruct;

    class RNS2_3DS_EventHandler
    {
    public:
        RNS2_3DS_EventHandler() = default;

        // +0x0
        virtual ~RNS2_3DS_EventHandler();

        // +0x8
        virtual void OnRNS2_3DS_Recv(RNS2_3DS_RecvStruct *rs) = 0;

        // +0xC
        virtual void DeallocRNS2_3DS_RecvStruct(RNS2_3DS_RecvStruct *rs, const char *file, unsigned int line) = 0;

        // +0x10
        virtual RNS2_3DS_RecvStruct *AllocRNS2_3DS_RecvStruct(const char *file, unsigned int line) = 0;

    private:
    };

    constexpr size_t MAXIMUM_MTU_SIZE = 0x5D4;    // 1492

    class RNS2_3DS;

    struct RNS2_3DS_RecvStruct
    {
        char          data[MAXIMUM_MTU_SIZE];    // +0x0
        int           bytesRead;    // +0x5D4
        SystemAddress systemAddress;    // +0x5D8
        u64           timeRead;    // +0x5E8
        RNS2_3DS     *socket;    // +0x5F0
    };

    struct RNS2_3DS_BindParameters
    {
        int                    m0x0;
        int                    m0x4;
        int                    m0x8;
        char                   m0xC;
        char                   m0xD;
        RNS2_3DS_EventHandler *eventHandler;    // +0x10
        int                    m0x14;
        int                    m0x18;
        int                    m0x1C;
    };

    struct RNS2_SendParameters
    {
        void  *data;    // +0x0
        size_t length;    // +0x4
    };

    extern "C" void RNS2_3DS_ThreadEntry(void *);

    class IRNS2_3DS
    {
    public:
        // +0x0
        virtual ~IRNS2_3DS() = default;

        // +0x8
        virtual int Send(RNS2_SendParameters *params) = 0;

        // +0xC
        virtual void vFunc0xC() = delete;

    private:
    };

    //"C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\raknet\\RakNetSocket2_3DS.cpp"
    class RNS2_3DS : public IRNS2_3DS
    {
    public:
        // +0x0
        virtual ~RNS2_3DS();

        int Send(RNS2_SendParameters *params);

        // FUN_0x61CA14
        // +0x10
        virtual void Bind(RNS2_3DS_BindParameters *bindParameters, const char *file, size_t line)
        {
        }

        int RecvFromLoopInt();

    public:
        // 0x9DAE10

        int                     m0x4;    // +0x4
        char                    socketType;    // +0x8
        SystemAddress           m0xC;    // +0xC
        int                     userConnectionSocketIndex;    // +0x18
        RNS2_3DS_BindParameters binding;    // +0x1C
        char                    m0x3C;    // +0x3C
        nn::os::Thread         *receiveThread;    // +0x40
        LocklessUint32_t        isRecvFromLoopThreadActive;    // +0x44
        char                    endThreads;    // +0x48
    };

}    // namespace MC3DSPluginFramework::RakNet