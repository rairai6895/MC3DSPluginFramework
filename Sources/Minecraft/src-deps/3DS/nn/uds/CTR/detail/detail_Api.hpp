#pragma once

#include "../../../os/os_ThreadLocalStorage.hpp"
#include "../../../svc/svc_Api.hpp"
#include "../uds_Types.hpp"

namespace nn::uds::CTR::detail
{
    // FUN_0x4C6F7C
    Result PullPacket(Handle &handle, EndpointDescriptor endPoint, void *buffer, int sizeInWords, size_t maxSize, size_t *receivedSize, u16 *sourceNodeId)
    {
        u32 *commands = os::GetIpcCommandBuffer();
        commands[0]   = 0x1400C0;
        commands[1]   = endPoint.id;
        commands[2]   = sizeInWords;
        commands[3]   = maxSize;

        u32 *buf   = os::GetIpcStaticBuffers();
        u32  save0 = buf[0];
        u32  save1 = buf[1];
        buf[0]     = sizeInWords << 0x10 | 2;
        buf[1]     = (u32)buffer;
        Result res = nn::svc::SendSyncRequest(handle);
        buf[0]     = save0;
        buf[1]     = save1;

        if (-1 < res)
        {
            *receivedSize = commands[2];
            *sourceNodeId = commands[3];
            res           = commands[1];
        }

        return res;
    }
}    // namespace nn::uds::CTR::detail