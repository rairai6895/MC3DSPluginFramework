#pragma once

#include "ChunkPos.hpp"

#include "Level.hpp"
#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"
#include "Minecraft/Common/Platform/Threading/BackGroundWorker.hpp"
#include "Minecraft/gstd/gstd_multimap.hpp"
#include "SubChunkBlockPos.hpp"

namespace MC3DSPluginFramework
{
    class Dimension;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\RuntimeLightingManager.cpp"
    class RuntimeLightingManager
    {
    public:
        struct LightingChunkEntry
        {
            gstd::vector<SubChunkBlockPos> sections[8];
        };

    public:
        friend class LightingTask;

        void checkForRelightingTask();
        void addBlockToLighting(const BlockPos &pos);

        // void scheduleTask();

    private:
        gstd::multimap<ChunkPos, LightingChunkEntry> mLevelChunksToLight;    // +0x0
        unknown_vector_t                             m0x1C;
        unknown_vector_t                             m0x28;
        unknown_vector_t                             m0x34;
        Dimension                                   *mDimension;    // +0x40
        bool                                         mTaskQueued;    // +0x44
    };

    class LightingTask : public Task
    {
        USE_GAME_ALLOCATOR
    public:
        LightingTask(RuntimeLightingManager *mgr) :
            ctx(new RuntimeLightingManager *(mgr))    // use ctru memory
        {
        }

        // FUN_0x700AA8
        // +0x0
        Task *clone() const override
        {
            return new LightingTask(*ctx);
        }

        // +0x4
        ~LightingTask() override
        {
            delete ctx;
        }

        // FUN_0x3D95D0
        // +0xC
        bool operator()() override
        {
            RuntimeLightingManager *mgr = *ctx;
            mgr->checkForRelightingTask();
            if (mgr->mLevelChunksToLight.empty())
            {
                mgr->mTaskQueued = false;
                return true;
            }

            return false;

            // test
            /*
            RuntimeLightingManager *mgr = *ctx;
            mgr->checkForRelightingTask();
            mgr->mTaskQueued = false;
            if (!mgr->mLevelChunksToLight.empty())
            {
                mgr->scheduleTask();
            }
            return mgr->mLevelChunksToLight.empty();
            */
        }

    private:
        // 0x9BCF48

        RuntimeLightingManager **ctx;    // +0x4
    };
}    // namespace MC3DSPluginFramework