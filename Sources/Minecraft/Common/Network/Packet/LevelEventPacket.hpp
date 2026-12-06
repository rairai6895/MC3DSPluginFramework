#pragma once

#include "Minecraft/Common/World/Phys/Vec3.hpp"
#include "Packet.hpp"

namespace MC3DSPluginFramework
{
    class LevelEventPacket : public Packet
    {
        USE_GAME_ALLOCATOR
    public:
        LevelEventPacket(int event, const Vec3<float> &pos, int data) :
            mEvent(event),
            mPos(pos),
            mData(data)
        {
        }

        // FUN_0x6E161C
        // +0x8
        int getId() const override
        {
            return 0x1A;
        }

        // FUN_0x6E1670
        // +0xC
        gstd::string getName() const override
        {
            return "LevelEventPacket";
        }

        // FUN_0x6E1624
        // +0x10
        void write(BinaryStream &stream) const override
        {
            stream.writeVarInt(mEvent);
            stream.writeVec3(mPos);
            stream.writeVarInt(mData);
        }

        // FUN_0x321F68
        // +0x14
        void read(ReadOnlyBinaryStream &stream) override
        {
            mEvent = stream.readVarInt();
            mPos   = stream.readVec3();
            mData  = stream.readVarInt();
        }

        // FUN_0x6E1658
        // +0x18
        void handle(const NetworkIdentifier &id, NetEventCallback &callback) const override
        {
            reinterpret_cast<void (*)(const LevelEventPacket *, const NetworkIdentifier &, NetEventCallback &)>(0x6E1658)(this, id, callback);
        }

    private:
        int         mEvent;    // +0x8
        Vec3<float> mPos;    // +0xC
        int         mData;    // +0x18
    };
}    // namespace MC3DSPluginFramework