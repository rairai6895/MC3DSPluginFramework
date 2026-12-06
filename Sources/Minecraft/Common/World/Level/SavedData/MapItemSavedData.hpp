#pragma once

#include "MapItemTrackedEntity.hpp"
#include "Minecraft/Common/CommonTypes.hpp"
#include "Minecraft/Common/Util/BoxedPtr.hpp"
#include "SavedData.hpp"

namespace MC3DSPluginFramework
{
    class MapItemSavedData : public SavedData
    {
        USE_GAME_ALLOCATOR
    public:
        MapItemSavedData(UniqueID uuid);

        void load(CompoundTag &tag) override {}
        void save(CompoundTag &tag) override {}

        BoxedPtr::Shared<MapItemTrackedEntity> addTrackedMapEntity(Entity *e, int decorationTyp);

        struct MapDecorationData
        {
            gstd::string m0x0;
            s8           m0x4;
            s8           mX;    //+0x5
            s8           mY;    //+0x6
            s8           mRot;    //+0x7
            float        m0x8;
            float        m0xC;
            float        m0x10;
            float        m0x14;
        };

        struct MapDecoration
        {
            char                                m0x0;
            int                                 m0x4;
            u64                                 m0x8;
            int                                 m0x10;
            int                                 m0x14;
            int                                 m0x18;
            int                                 m0x1C;
            BoxedPtr::Shared<MapDecorationData> m0x20;
        };

    private:
        // 0x9B3BF4

    public:
        int                         m0xC;
        int                         m0x10;
        int                         m0x14;
        int                         m0x18;
        int                         m0x1C;
        gstd::vector<int>           m0x20;    // pallet?
        unknown_vector_t            m0x2C;
        char                        m0x38;
        char                        m0x39;
        gstd::vector<MapDecoration> m0x3C;
        UniqueID                    m0x48;
        UniqueID                    m0x50;
        char                        m0x58;
        char                        m0x59;
        int                         m0x5C;
    };
}    // namespace MC3DSPluginFramework