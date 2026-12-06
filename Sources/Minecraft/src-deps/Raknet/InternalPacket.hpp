#pragma once

#include "RakNetTime.hpp"

namespace MC3DSPluginFramework::RakNet
{
    typedef u32 uint24_t;

    typedef u16               SplitPacketIdType;
    typedef uint24_t          MessageNumberType;
    typedef MessageNumberType OrderingIndexType;
    typedef TimeUS            RemoteSystemTimeType;

    struct InternalPacketRefCountedData
    {
        unsigned char *sharedDataBlock;
        unsigned int   refCount;
    };

    class InternalPacket
    {
    public:
    private:
    };
}    // namespace MC3DSPluginFramework::RakNet