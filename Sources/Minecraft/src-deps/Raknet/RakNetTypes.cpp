#include "RakNetTypes.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/gstd/gstd_cstring.hpp"
#include <arpa/inet.h>

namespace MC3DSPluginFramework::RakNet
{
    // FUN_0x609B0C
    // 戻り値: 1 = 成功、0 = 失敗(ホスト名で、localhost でもない場合)
    bool SystemAddress::FromString(const char *str, char portDelineator /* 本来は ':' や '|' */)
    {
        // ---- 1. 英字を含むならホスト名として扱う ----
        for (const char *p = str; *p != '\0'; ++p)
        {
            if (isalpha((unsigned char)*p))
            {
                // "localhost" の先頭9文字だけ特別扱い(大小文字無視)
                if (gstd::strncasecmp(str, "localhost", 9) != 0)
                {
                    // DNS解決は未実装。空のアドレスにして失敗を返す
                    *this = UNASSIGNED_SYSTEM_ADDRESS;
                    return false;
                }
                sin_addr = 0;    // localhost は addr = 0 として扱う
                if (str[9] == '\0')
                {
                    return true;
                }
                unsigned int port = atoi(str + 9);    // "localhost" の直後の数字をポートとして読む
                debugPort         = (uint16_t)port;
                sin_port          = htons((uint16_t)port);
                return true;
            }
        }

        // ---- 2. 数字と '.' からなる文字列(IPv4) ----
        char ipPart[22 + 2];
        char portPart[10 + 2];
        int  i = 0;

        // 区切り文字か、数字・'.' 以外が来るまで IP 部分をコピー(最大22文字)
        while (str[i] != '\0' &&
               str[i] != portDelineator &&
               i < 22 &&
               (str[i] == '.' || isdigit((unsigned char)str[i])))
        {
            ipPart[i] = str[i];
            ++i;
        }
        ipPart[i] = '\0';

        // 区切りの後ろの数字をポートとしてコピー(最大10文字)
        portPart[0] = '\0';
        if (str[i] != '\0' && str[i + 1] != '\0')
        {
            int n = 0;
            int j = i;
            while (n < 10)
            {
                char c = str[j + 1];
                if (c == '\0' || j + 1 >= 32 || !isdigit((unsigned char)c))
                    break;
                portPart[n++] = c;
                ++j;
            }
            portPart[n] = '\0';
        }

        // IP 部分があれば addr を設定
        if (ipPart[0] != '\0')
        {
            sin_addr = 0;    // ★ デコンパイル上は 0 を代入するだけ。inet_addr 相当は見当たらない
        }

        // ポート部分があれば port を設定
        if (portPart[0] != '\0')
        {
            unsigned int port = atoi(portPart);
            sin_port          = htons((uint16_t)port);
            debugPort         = (uint16_t)port;
        }
        return true;
    }

    // FUN_0x609DCC
    SystemAddress::SystemAddress() :
        sin_family(2),
        sin_port(0),
        sin_addr(0),
        debugPort(0),
        systemIndex(-1)
    {
    }

    // FUN_0x609D60
    SystemAddress::SystemAddress(const char *addr, short port)
    {
        sin_family = AF_INET;    // 2
        if (!FromString(addr, 0))
        {
            *this = UNASSIGNED_SYSTEM_ADDRESS;
        }
        else
        {
            sin_port  = htons(port);
            debugPort = port;
        }
        systemIndex = 0xFFFF;
    }

    // FUN_0x728994
    bool SystemAddress::operator<(const SystemAddress &rhs) const
    {
        if (this->sin_port == rhs.sin_port)
            return this->sin_addr < rhs.sin_addr;

        return this->sin_port < rhs.sin_port;
    }

    // FUN_0x728960
    bool SystemAddress::operator==(const SystemAddress &rhs) const
    {
        return this->sin_port == rhs.sin_port && sin_family == AF_INET && this->sin_addr == rhs.sin_addr;
    }

    // FUN_0x728834
    bool SystemAddress::EqualsExcludingPort(const SystemAddress &rhs) const
    {
        return this->sin_family == AF_INET && this->sin_addr == rhs.sin_addr;
    }

    int SystemAddress::ToInteger() const
    {
        return reinterpret_cast<int (*)(const SystemAddress *)>(0x14AC1C)(this);
    }

    // FUN_0x728750
    int SystemAddress::GetIPVersion() const
    {
        return (sin_family == AF_INET) ? 4 : 6;
    }

    void SystemAddress::ToString(bool writePort, char *dest, char portDelineator) const
    {
        reinterpret_cast<void (*)(const SystemAddress *, bool, char *, char)>(0x728868)(this, writePort, dest, portDelineator);
    }

    // FUN_0x728920
    const char *SystemAddress::ToString(bool writePort, char portDelineator) const
    {
        u8 &strIndex = *(u8 *)0xA357C4;
        using type   = char[8][28];
        type &str    = *reinterpret_cast<type *>(0xB2AEA0);
        char *dest   = str[strIndex++ & 7];
        ToString(writePort, dest, portDelineator);
        return dest;
    }

    // FUN_0x72885C
    u16 SystemAddress::GetPortNetworkOrder() const
    {
        return sin_port << 8 | sin_port >> 8;
    }

    // FUN_0x609CF0
    bool SystemAddress::FromStringExplicitPort(const char *ip, u16 port)
    {
        reinterpret_cast<bool (*)(SystemAddress *, const char *, u16)>(0x609CF0)(this, ip, port);
    }

    bool RakNetGUID::operator==(const RakNetGUID &rhs) const
    {
        return g == rhs.g;
    }

    // FUN_0x72871C
    bool RakNetGUID::operator!=(const RakNetGUID &rhs) const
    {
        return g != rhs.g;
    }

    // FUN_0x610424
    SocketDescriptor::SocketDescriptor(u16 _port, char *_hostAddress) :
        port(_port),
        blockingSocket(true),
        remotePortRakNetWasStartedOn_PS3_PSP2(0),
        extraSocketOptions(0),
        socketFamily(AF_INET)
    {
        if (!_hostAddress)
            hostAddress[0] = '\0';
        else
            gstd::strcpy(hostAddress, _hostAddress);
    }

}    // namespace MC3DSPluginFramework::RakNet