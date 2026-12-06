#include "Dimension.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x66D214
    void Dimension::sendPacketForPosition(const BlockPos &pos, const Packet &packet, Player *except)
    {
        reinterpret_cast<void (*)(Dimension *, const BlockPos &, const Packet &, Player *)>(0x66D214)(this, pos, packet, except);
    }

    // FUN_0x66D06C
    void Dimension::addBlockToLighting(const BlockPos &pos)
    {
        if (mRuntimeLightingManager)
            mRuntimeLightingManager->addBlockToLighting(pos);
    }
}    // namespace MC3DSPluginFramework