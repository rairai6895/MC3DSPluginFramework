#pragma once

#include "Minecraft/Common/World/Entity/UniqueID.hpp"
#include "Minecraft/Common/World/Level/BlockPos.hpp"
#include "Minecraft/Common/World/Phys/Vec3.hpp"
#include "Minecraft/gstd/gstd_string.hpp"

namespace MC3DSPluginFramework
{
    class ReadOnlyBinaryStream
    {
    public:
        // FUN_0x3FA0CC
        int readVarInt()
        {
            return reinterpret_cast<int (*)(ReadOnlyBinaryStream *)>(0x3FA0CC)(this);
        }

        // FUN_0x3F9A58
        s64 readVarInt64()
        {
            return reinterpret_cast<s64 (*)(ReadOnlyBinaryStream *)>(0x3F9A58)(this);
        }

        // FUN_0x7E1B54
        u64 readUnsignedInt64()
        {
            u64 res;
            reinterpret_cast<void (*)(u64 *, ReadOnlyBinaryStream *)>(0x7E1B54)(&res, this);
            return res;
        }

        // FUN_0x7E1B3C
        UniqueID readUniqueID()
        {
            return UniqueID(readVarInt64());
        }

        // FUN_0x7E2810
        BlockPos readBlockPos()
        {
            return reinterpret_cast<BlockPos (*)(ReadOnlyBinaryStream *)>(0x7E2810)(this);
        }

        // FUN_0x7E2E74
        Vec3<float> readVec3()
        {
            return reinterpret_cast<Vec3<float> (*)(ReadOnlyBinaryStream *)>(0x7E2E74)(this);
        }

        // FUN_0x3F9DB8
        char readByte()
        {
            return reinterpret_cast<char (*)(ReadOnlyBinaryStream *)>(0x3F9DB8)(this);
        }

        // FUN_0x3F9D90
        bool readBool()
        {
            return reinterpret_cast<bool (*)(ReadOnlyBinaryStream *)>(0x3F9D90)(this);
        }

    private:
    };

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\network\\BinaryStream.cpp
    class BinaryStream
    {
    public:
        void writeUnsignedVarInt(u32 value)
        {
            do
            {
                u8 byte = value & 0x7F;
                value >>= 7;
                if (value != 0)
                    byte |= 0x80;

                mBuffer->append(reinterpret_cast<const char *>(&byte), 1);    // writeByte 相当
            } while (value);
        }

        // FUN_0x7D9AA8
        void writeUniqueID(UniqueID id)
        {
            writeVarInt64(id.raw);
        }

        // FUN_0x1BC824
        void writeByte(char value)
        {
            reinterpret_cast<void (*)(BinaryStream *, char)>(0x1BC824)(this, value);
        }

        // FUN_0x1BC620
        void writeVarInt(int value)
        {
            reinterpret_cast<void (*)(BinaryStream *, int)>(0x1BC620)(this, value);
        }

        // FUN_0x1BC7DC
        void writeBool(bool value)
        {
            reinterpret_cast<void (*)(BinaryStream *, bool)>(0x1BC7DC)(this, value);
        }

        // FUN_0x7DA49C
        void writeBlockPos(const BlockPos &pos)
        {
            reinterpret_cast<void (*)(BinaryStream *, const BlockPos &)>(0x7DA49C)(this, pos);
        }

        // FUN_0x1BC320
        void writeVarInt64(s64 value)
        {
            reinterpret_cast<void (*)(BinaryStream *, s64)>(0x1BC320)(this, value);
        }

        // FUN_0x0x7D9AD8
        void writeUnsignedInt64(u64 value)
        {
            reinterpret_cast<void (*)(BinaryStream *, u64 *)>(0x7D9AD8)(this, &value);
        }

        // FUN_0x7DA71C
        void writeVec3(const Vec3<float> &vec)
        {
            reinterpret_cast<void (*)(BinaryStream *, const Vec3<float> &)>(0x7DA71C)(this, vec);
        }

        gstd::string getAndReleaseData()
        {
            gstd::string out(*mBuffer);
            mBuffer->clear();
            mReadPointer = 0;
            return out;
        }

    private:
        int           mReadPointer;    // +0x4
        gstd::string  m0x8;    // +0x8
        gstd::string *m0xC;    // +0xC
        gstd::string  m0x10;    // +0x10
        gstd::string *mBuffer;    // +0x14
    };
}    // namespace MC3DSPluginFramework