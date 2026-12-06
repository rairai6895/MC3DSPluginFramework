#include "MapItemSavedData.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x3279C0
    MapItemSavedData::MapItemSavedData(UniqueID uuid) :
        SavedData(uuid),
        m0xC(0),
        m0x10(0),
        m0x14(0),
        m0x20(128 * 128),
        m0x38(0),
        m0x39(0),
        m0x48(uuid),
        m0x58(0),
        m0x59(0)
    {
    }

    // FUN_0x325610
    BoxedPtr::Shared<MapItemTrackedEntity> MapItemSavedData::addTrackedMapEntity(Entity *e, int decorationTyp)
    {
        return reinterpret_cast<BoxedPtr::Shared<MapItemTrackedEntity> (*)(MapItemSavedData *, Entity *, int)>(0x325610)(this, e, decorationTyp);
    }

}    // namespace MC3DSPluginFramework