#include "Spawner.hpp"

namespace MC3DSPluginFramework
{
    Mob *Spawner::spawnItem(BlockSource &region, const ItemInstance &item, Entity *parent, const Vec3<float> &pos, int throwTime)
    {
        return reinterpret_cast<Mob *(*)(Spawner *, BlockSource &, const ItemInstance &, Entity *, const Vec3<float> &, int)>(0x645218)(this, region, item, parent, pos, throwTime);
    }
}    // namespace MC3DSPluginFramework