#pragma once

#include "Packet.hpp"

namespace MC3DSPluginFramework
{
    class RemoveBlockPacket : public Packet
    {
    public:
        RemoveBlockPacket(const BlockPos &pos) :
            mPos(pos)
        {
        }

        // FUN_0x6F1AB8
        // +0x8
        int getId() const override
        {
            return 0x15;
        }

        // FUN_0x6F1AD8
        // +0xC
        gstd::string getName() const override
        {
            return "RemoveBlockPacket";
        }

        // FUN_0x7DA48C
        // +0x10
        void write(BinaryStream &stream) const override
        {
            stream.writeBlockPos(mPos);
        }

        // FUN_0x378D54
        // +0x14
        void read(ReadOnlyBinaryStream &stream) override
        {
            mPos = stream.readBlockPos();
        }

        // FUN_0x6F1AC0
        // +0x18
        void handle(const NetworkIdentifier &id, NetEventCallback &callback) const override
        {
            reinterpret_cast<void (*)(const RemoveBlockPacket *, const NetworkIdentifier &, NetEventCallback &)>(0x6F1AC0)(this, id, callback);
        }

    private:
        // 0x9B85E0

        BlockPos mPos;    // +0x8
    };
}    // namespace MC3DSPluginFramework