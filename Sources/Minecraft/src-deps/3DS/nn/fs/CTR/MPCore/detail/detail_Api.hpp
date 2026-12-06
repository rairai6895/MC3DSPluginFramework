#pragma once

namespace nn::fs::CTR::MPCore::detail
{
    // FUN_0x1229C4
    inline void LatencyEmulation(bool isRead)
    {
        reinterpret_cast<void (*)(bool)>(0x1229C4)(isRead);
    }
}    // namespace nn::fs::CTR::MPCore::detail