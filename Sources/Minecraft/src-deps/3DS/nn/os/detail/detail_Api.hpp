#pragma once

#include "../os_AddressSpaceManager.hpp"

namespace nn::os
{
    class StackMemoryBlock;

    namespace detail
    {
        inline s32 ConvertLibraryToSvcPriority(s32 priority)
        {
            if (priority <= 32)
            {
                return priority + 32;
            }
            if (static_cast<u32>(priority) - 0x5109D500u <= 39)
            {
                return priority - 0x5109D500u + 24;
            }
            if (static_cast<u32>(priority) - 0x6C8DA500u <= 64)
            {
                return priority - 0x6C8DA500u;
            }
            return -1;
        }

        static inline AddressSpaceManager &s_MemoryBlockSpace     = *(AddressSpaceManager *)0xB2A698;
        static inline bool                 s_IsMemoryBlockEnabled = *(bool *)0x0A35754;

        void FreeToMemoryBlockSpace(MemoryBlockBase *block);
        void Switch(nn::os::StackMemoryBlock *to, nn::os::StackMemoryBlock *from);
        bool IsMemoryBlockEnabled();
        u32  AllocateFromMemoryBlockSpace(MemoryBlockBase *block, size_t size);
    }    // namespace detail

}    // namespace nn::os