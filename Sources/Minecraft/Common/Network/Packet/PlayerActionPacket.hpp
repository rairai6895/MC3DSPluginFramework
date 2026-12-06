#pragma once

#include "Minecraft/Common/World/Level/BlockPos.hpp"
#include "Minecraft/Common/World/Phys/HitResult.hpp"
#include "Packet.hpp"

namespace MC3DSPluginFramework
{
    class PlayerActionPacket : public Packet
    {
        USE_GAME_ALLOCATOR
    public:
        enum Action {
            StartBreak,
            AbortBreak,
            StopBreak
        };

    public:
        PlayerActionPacket(RuntimeID id, int actionId, const BlockPos &pos, BlockFace face) :
            mPos(pos),
            mFace(face),
            mActionId(actionId),
            mRuntimeId(id)
        {
        }

        ~PlayerActionPacket() override = default;

        // FUN_0x6F8498
        // +0x8
        int getId() const override
        {
            return 0x24;
        }

        // FUN_0x6F84F8
        // +0xC
        gstd::string getName() const override
        {
            return "PlayerActionPacket";
        }

        // FUN_0x6F84A0
        // +0x10
        void write(BinaryStream &stream) const override
        {
            stream.writeUnsignedInt64(mRuntimeId.raw);
            stream.writeVarInt(mActionId);
            stream.writeBlockPos(mPos);
            stream.writeVarInt(mFace);
        }

        // FUN_0x3A5088
        // +0x14
        void read(ReadOnlyBinaryStream &stream) override
        {
            mRuntimeId = RuntimeID(stream.readUnsignedInt64());
            mActionId  = stream.readVarInt();
            mPos       = stream.readBlockPos();
            mFace      = stream.readVarInt();
        }

        // FUN_0x6F84E0
        // +0x18
        void handle(const NetworkIdentifier &id, NetEventCallback &callback) const override
        {
            reinterpret_cast<void (*)(const PlayerActionPacket *, const NetworkIdentifier &, NetEventCallback &)>(0x6F84E0)(this, id, callback);
        }

    private:
        // 0x9BA51C

        BlockPos  mPos;    // +0x8
        int       mFace;    // +0x14
        int       mActionId;    // +0x18
        RuntimeID mRuntimeId;    // +0x20
    };
}    // namespace MC3DSPluginFramework