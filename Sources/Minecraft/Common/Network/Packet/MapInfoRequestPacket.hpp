#pragma once

#include "Minecraft/Common/World/Entity/UniqueID.hpp"
#include "Packet.hpp"

namespace MC3DSPluginFramework
{
    class MapInfoRequestPacket : public Packet
    {
        USE_GAME_ALLOCATOR
    public:
        MapInfoRequestPacket(s64 uuid) :
            mMapId(uuid)
        {
        }

        ~MapInfoRequestPacket() override;

        // FUN_0x702F3C
        int getId() const override
        {
            return 0x44;
        }

        // FUN_0x702F6C
        gstd::string getName() const override
        {
            return "MapInfoRequestPacket";
        }

        // FUN_0x702F44
        void write(BinaryStream &stream) const override
        {
            stream.writeUniqueID(mMapId);
        }

        // FUN_0x3F4A80
        void read(ReadOnlyBinaryStream &stream) override
        {
            mMapId = stream.readUniqueID();
        }

        // FUN_0x702F54
        void handle(const NetworkIdentifier &id, NetEventCallback &callback) const override
        {
            // callback.handle(id, *this);
        }

    private:
        // 0x9BEAC4

        UniqueID mMapId;    // +0x8
    };
}    // namespace MC3DSPluginFramework