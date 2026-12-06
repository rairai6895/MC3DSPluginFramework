#pragma once

#include "../Logger.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/src-deps/Raknet/RakNetTypes.hpp"

namespace MC3DSPluginFramework
{
    class SocketAddress
    {
    public:
        using Address_t = u32;

        u16       port1;
        u16       port2;
        Address_t addr;
    };

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\NetworkIdentifier.h
    class NetworkIdentifier
    {
        USE_GAME_ALLOCATOR
    public:
        enum Type {
            RakNet,
            Address
        };

        bool isType(Type type) const
        {
            return mType == type;
        }

        SocketAddress getSocketAddress() const
        {
            Type Type_Address = Type::Address;
            ASSERT(isType(Type_Address), "Identifier is not an Address");
            return mSocketAddress;
        }

        // FUN_0x6EFAA0
        bool equalsTypeData(const NetworkIdentifier &other) const
        {
            switch (mType)
            {
                case Type::RakNet:
                    return mGuid == other.mGuid;

                case Type::Address: {
                    SocketAddress address       = getSocketAddress();
                    SocketAddress other_address = other.getSocketAddress();

                    if (address.port2 != other_address.port2)
                        return false;

                    return gstd::memcmp(&address.addr, &other_address.addr, sizeof(SocketAddress::Address_t)) == 0;
                }
                case 2:
                case 3:
                    return true;

                default:
                    return false;
            }
        }

        bool operator==(const NetworkIdentifier &rhs) const
        {
            if (this->mType == rhs.mType)
                return equalsTypeData(rhs);

            return false;
        }

    private:
        static inline SocketAddress &mLocalAddress = *(SocketAddress *)0x91BD10;

    private:
        RakNet::RakNetGUID mGuid;    // +0x0
        SocketAddress      mSocketAddress;    // +0x10
        Type               mType;    // +0x18
        // padding +0x1C
    };
    static_assert(sizeof(NetworkIdentifier) == 0x20);
}    // namespace MC3DSPluginFramework