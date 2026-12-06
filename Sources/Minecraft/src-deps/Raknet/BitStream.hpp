#pragma once

#include "Minecraft/gstd/gstd_cstring.hpp"
#include "RakMemoryOverride.hpp"
#include "RakNetTypes.hpp"
#include <arpa/inet.h>

namespace MC3DSPluginFramework::RakNet
{
    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\raknet\\BitStream.cpp
    class BitStream
    {
    public:
        // FUN_0x61D8C4
        BitStream(char *_data, size_t lengthInBytes, bool _copyData) :
            copyData(_copyData),
            readOffset(0),
            numberOfBitsUsed(lengthInBytes << 3),
            numberOfBitsAllocated(lengthInBytes << 3)
        {
            if (!_copyData)
            {
                this->data = _data;
                return;
            }

            if (lengthInBytes == 0)
            {
                this->data = nullptr;
            }
            else
            {
                if (lengthInBytes < 0x100)
                {
                    this->numberOfBitsAllocated = 256 << 3;    // 0x800
                    this->data                  = stackData;
                }
                else
                {
                    this->data = reinterpret_cast<char *>(rakMalloc(lengthInBytes, __FILE__, __LINE__));
                }
                gstd::memcpy(data, _data, lengthInBytes);
            }
        }

        BitSize_t GetNumberOfBytesUsed() const
        {
            return numberOfBitsUsed + 7 >> 3;
        }

        BitSize_t GetNumberOfBitsUsed() const
        {
            return numberOfBitsUsed;
        }

        char *GetData() const
        {
            return data;
        }

        // FUN_0x61D0F0
        static bool IsNetworkOrderInternal()
        {
            static u32 &htonlValue = *(u32 *)0xA357BC;    // htonl(12345);
            return htonlValue == 12345;
        }

        void SetWriteOffset(const BitSize_t offset)
        {
            numberOfBitsUsed = offset;
        }

        bool ReadBits(u8 *inOutByteArray, BitSize_t numberOfBitsToRead, bool alignBitsToRight)
        {
            return reinterpret_cast<bool (*)(BitStream *, u8 *, BitSize_t, bool)>(0x61D690)(this, inOutByteArray, numberOfBitsToRead, alignBitsToRight);
        }

        // FUN_0x61D7D4
        void WriteBits(const u8 *inByteArray, BitSize_t numberOfBitsToWrite, bool rightAlignedBits)
        {
            reinterpret_cast<bool (*)(BitStream *, const u8 *, BitSize_t, bool)>(0x61D7D4)(this, inByteArray, numberOfBitsToWrite, rightAlignedBits);
        }

        void ReverseBytes(u8 *inByteArray, u8 *inOutByteArray, size_t length)
        {
            reinterpret_cast<void (*)(BitStream *, u8 *, u8 *, size_t)>(0x61CB88)(this, inByteArray, inOutByteArray, length);
        }

        template <typename templateType>
        bool Read(templateType &outTemplateVar)
        {
            if (sizeof(templateType) == 1 || IsNetworkOrderInternal())
                return ReadBits((u8 *)&outTemplateVar, sizeof(templateType) * 8, true);

            u8 tmp[sizeof(templateType)];
            if (!ReadBits(tmp, sizeof(templateType) * 8, true))
                return false;

            ReverseBytes(tmp, (u8 *)&outTemplateVar, sizeof(templateType));
            return true;
        }

        template <class templateType>
        void Write(const templateType &inTemplateVar)
        {
            if (sizeof(inTemplateVar) == 1 || IsNetworkOrderInternal())
            {
                WriteBits((const u8 *)&inTemplateVar, sizeof(templateType) * 8, true);
                return;
            }

            u8 output[sizeof(templateType)];
            ReverseBytes((u8 *)&inTemplateVar, output, sizeof(templateType));
            WriteBits(output, sizeof(templateType) * 8, true);
        }

    private:
        BitSize_t numberOfBitsUsed;
        int       numberOfBitsAllocated;
        int       readOffset;
        char     *data;
        bool      copyData;
        char      stackData[256];
    };
}    // namespace MC3DSPluginFramework::RakNet