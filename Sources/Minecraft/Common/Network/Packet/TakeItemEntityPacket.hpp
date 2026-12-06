#pragma once

#include "Packet.hpp"

namespace MC3DSPluginFramework
{
    class TakeItemEntityPacket : public Packet
    {
        USE_GAME_ALLOCATOR
    public:
        // FUN_0x704848
        int getId() const override
        {
            return 0x11;
        }

        // FUN_0x704890
        gstd::string getName() const override
        {
            return "TakeItemEntityPacket";
        }

        // FUN_0x704850
        void write(BinaryStream &stream) const override;

        // FUN_0x406134
        void read(ReadOnlyBinaryStream &stream) override;

        // FUN_0x704878
        void handle(const NetworkIdentifier &id, NetEventCallback &callback) const override;

    private:
        // 0x9BF97C
    };
}    // namespace MC3DSPluginFramework