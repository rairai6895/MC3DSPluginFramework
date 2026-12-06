#pragma once

#include "Minecraft/gstd/gstd_string.hpp"

namespace MC3DSPluginFramework
{
    class Entity;
    class LocalPlayer;

    class BossEventListener
    {
    public:
        BossEventListener()          = default;
        virtual ~BossEventListener() = default;

        virtual void onBossEvent(int eventType, Entity *boss, u64 bossUniqueId);

    private:
    };
}    // namespace MC3DSPluginFramework