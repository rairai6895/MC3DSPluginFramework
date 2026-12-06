#include "os_StackMemoryBlock.hpp"
#include "CTR/detail/detail_Api.hpp"
#include "detail/detail_Api.hpp"

namespace nn::os
{

    namespace detail
    {

        // FUN_0x1384C8
        void CallOnStack(u32 stackTop, void (*f)(StackMemoryBlock *), StackMemoryBlock *arg, u32 returnAddress)
        {
            asm volatile(
                "mov sp, r0\n"
                "mov r0, r2\n"
                "mov lr, r3\n"
                "bx r1\n"
            );
        }
    }    // namespace detail
}    // namespace nn::os

extern "C" {

// FUN_0x7C7078
// FUN_0x7C707C
void nnosStackMemoryBlockFree(nn::os::StackMemoryBlock *block)
{
    if (block->GetAddress())
        nn::os::detail::FreeToMemoryBlockSpace(block);
}

// FUN_0x7C70A0
void nnosStackMemoryBlockInitialize(nn::os::StackMemoryBlock *block)
{
    if (block)
    {
        block->mNext       = nullptr;
        block->mPrev       = nullptr;
        block->mAddress    = 0;
        block->mSize       = 0;
        block->mIsReadOnly = false;
    }
}

// FUN_0x7C7090
u32 nnosStackMemoryBlockGetStackBottom(nn::os::StackMemoryBlock *block)
{
    return block->mSize + block->mAddress;
}

// FUN_0x7C7000
void nnosStackMemoryBlockAllocate(nn::os::MemoryBlockBase *block, int size)
{
    if (!block)
        return;

    block->mNext       = nullptr;
    block->mPrev       = nullptr;
    block->mAddress    = 0;
    block->mSize       = 0;
    block->mIsReadOnly = false;

    if (nn::os::detail::IsMemoryBlockEnabled() && !block->mAddress)
    {
        if (nn::os::detail::AllocateFromMemoryBlockSpace(block, size + 0xFFFU & 0xFFFFF000) == 0)
            nn::os::CTR::detail::HandleInternalError(0xD8601837);
    }
}
}
