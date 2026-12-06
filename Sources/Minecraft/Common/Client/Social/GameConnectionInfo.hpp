#pragma once

#include "Minecraft/gstd/gstd_string.hpp"

namespace MC3DSPluginFramework::Social
{
    enum class ConnectionType : unsigned short {
        Undefined = 0xFFFF,
        Local     = 0,
        IPv4      = 1,
        IPv6      = 2,
        NAT       = 3,
        UPNP      = 4,
        UnknownIP = 5,
    };

    class GameConnectionInfo
    {
    public:
        GameConnectionInfo(ConnectionType type, const gstd::string &ip, int port, const gstd::string &_0xC, const gstd::string &_0x10, const gstd::string &_0x14, const gstd::string &_0x18, char _0x1C) :
            mType(type),
            mIp(ip),
            mPort(port),
            m0xC(_0xC),
            m0x10(_0x10),
            m0x14(_0x14),
            m0x18(_0x18),
            m0x1C(_0x1C)
        {
        }

        ConnectionType mType;    // +0x0
        gstd::string   mIp;    // +0x4
        int            mPort;    // +0x8
        gstd::string   m0xC;    // +0xC
        gstd::string   m0x10;    // +0x10
        gstd::string   m0x14;    // +0x14
        gstd::string   m0x18;    // +0x18
        char           m0x1C;    // +0x1C

        // FUN_0x729928
        const char *typeAsString() const
        {
            switch (this->mType)
            {
                case ConnectionType::Local:
                    return "Local";
                case ConnectionType::IPv4:
                    return "IPv4";
                case ConnectionType::IPv6:
                    return "IPv6";
                case ConnectionType::NAT:
                    return "NAT";
                case ConnectionType::UPNP:
                    return "UPNP";
                case ConnectionType::Undefined:
                    return "Undefined";
                default:
                    return "UNKNOWN";
            }
        };

    private:
    };
}    // namespace MC3DSPluginFramework::Social