#pragma once

#include "Minecraft/src-deps/3DS/nn/uds/CTR/detail/detail_Api.hpp"

namespace MC3DSPluginFramework::RakNet
{
    class SocketLayer_3DS
    {
    public:
        // FUN_0x0x107A40
        static SocketLayer_3DS *GetInstance()
        {
            return reinterpret_cast<SocketLayer_3DS *(*)()>(0x107A40)();
        }

        // FUN_0x2473C4
        int Send(void *data, size_t length)
        {
            reinterpret_cast<int (*)(SocketLayer_3DS *, void *, size_t)>(0x2473C4)(this, data, length);
        }

        // FUN_0x247540
        int ReceiveFrom(void *buffer, size_t size, size_t *receivedSize)
        {
            return reinterpret_cast<int (*)(SocketLayer_3DS *, void *, size_t, size_t *)>(0x247540)(this, buffer, size, receivedSize);
        }

    private:
    };
}    // namespace MC3DSPluginFramework::RakNet