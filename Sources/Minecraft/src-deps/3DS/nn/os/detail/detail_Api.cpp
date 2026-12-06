#include "detail_Api.hpp"
#include "../os_StackMemoryBlock.hpp"

namespace nn::os::detail
{
    // FUN_0x4BA814
    void FreeToMemoryBlockSpace(MemoryBlockBase *block)
    {
        s_MemoryBlockSpace.Free(block);
    }

    // FUN_0x4BA85C
    void Switch(nn::os::StackMemoryBlock *to, nn::os::StackMemoryBlock *from)
    {
        s_MemoryBlockSpace.Switch(to, from);
    }

    // FUN_0x4BA804
    bool IsMemoryBlockEnabled()
    {
        return s_IsMemoryBlockEnabled;
    }

    // FUN_0x4BA824
    u32 AllocateFromMemoryBlockSpace(MemoryBlockBase *block, size_t size)
    {
        return s_MemoryBlockSpace.Allocate(block, size, 0);
    }
}    // namespace nn::os::detail