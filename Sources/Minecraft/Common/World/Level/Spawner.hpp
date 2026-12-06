#pragma once

#include "../Phys/Vec3.hpp"

namespace MC3DSPluginFramework
{
    class Mob;
    class BlockSource;
    class ItemInstance;
    class Entity;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\Spawner.cpp"
    class Spawner
    {
        Mob *spawnItem(BlockSource &region, const ItemInstance &item, Entity *parent, const Vec3<float> &pos, int throwTime);
    };
}    // namespace MC3DSPluginFramework