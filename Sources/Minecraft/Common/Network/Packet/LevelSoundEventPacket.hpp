#pragma once

#include "Minecraft/Common/World/Phys/Vec3.hpp"
#include "Packet.hpp"

namespace MC3DSPluginFramework
{
    class LevelSoundEventPacket : public Packet
    {
        USE_GAME_ALLOCATOR
    public:
        LevelSoundEventPacket(char type, const Vec3<float> &pos, int data, char entityType, bool isBabyMob, bool isGlobal) :
            mType(type),
            mPos(pos),
            mData(data),
            mEntityType(entityType),
            mIsBabyMob(isBabyMob),
            mIsGlobal(isGlobal)
        {
        }

        // FUN_0x7060F8
        // +0x8
        int getId() const override
        {
            return 0x19;
        }

        // FUN_0x706170
        // +0xC
        gstd::string getName() const override
        {
            return "LevelSoundEventPacket";
        }

        // FUN_0x706100
        // +0x10
        void write(BinaryStream &stream) const override
        {
            stream.writeByte(mType);
            stream.writeVec3(mPos);
            stream.writeVarInt(mData);
            stream.writeVarInt(mEntityType);
            stream.writeBool(mIsBabyMob);
            stream.writeBool(mIsGlobal);
        }

        // FUN_0x41E568
        // +0x14
        void read(ReadOnlyBinaryStream &stream) override
        {
            mType       = stream.readByte();
            mPos        = stream.readVec3();
            mData       = stream.readVarInt();
            mEntityType = stream.readVarInt();
            mIsBabyMob  = stream.readBool();
            mIsGlobal   = stream.readBool();
        }

        // FUN_0x706158
        // +0x18
        void handle(const NetworkIdentifier &id, NetEventCallback &callback) const override
        {
            reinterpret_cast<void (*)(const LevelSoundEventPacket *, const NetworkIdentifier &, NetEventCallback &)>(0x706158)(this, id, callback);
        }

    private:
        // 0x9C0ABC

        char        mType;    // +0x6
        Vec3<float> mPos;    // +0x8
        int         mData;    // +0x14
        int         mEntityType;    // +0x18
        bool        mIsBabyMob;    // +0x1C
        bool        mIsGlobal;    // +0x1D
    };
}    // namespace MC3DSPluginFramework