#include "RuntimeLightingManager.hpp"
#include "Dimension/Dimension.hpp"
#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"
#include "Minecraft/Common/Platform/Threading/WorkerPool.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x452AC4
    void RuntimeLightingManager::checkForRelightingTask()
    {
        reinterpret_cast<void (*)(RuntimeLightingManager *)>(0x452AC4)(this);
    }

    // FUN_0x4523E4
    void RuntimeLightingManager::addBlockToLighting(const BlockPos &pos)
    {
        ASSERT_MAIN_THREAD;    // Added

        ChunkPos            cp(pos);
        LightingChunkEntry &entry = mLevelChunksToLight[cp];
        SubChunkBlockPos    sbp   = SubChunkBlockPos(ChunkBlockPos(pos));
        entry.sections[pos.y >> 4].push_back(sbp);

        if (mLevelChunksToLight.empty() || mTaskQueued)
            return;

        mTaskQueued = true;

        auto task = gstd::make_unique<LightingTask>(this);

        {
            BackGroundWorker *worker = WorkerPool::getFor(mDimension->getLevel()->m0x169C);
            auto              handle = worker->queue(*task, *(Task *)0xA32668, 1, -1);
        }

        checkForRelightingTask();    // 同期処理(なくてもいいかも？)

        if (mLevelChunksToLight.size() == 0)
            mTaskQueued = false;
    }

    // test
    /*
    void RuntimeLightingManager::scheduleTask()
    {
        mTaskQueued = true;

        auto task = gstd::make_unique<LightingTask>(this);

        BackGroundWorker *worker = WorkerPool::getFor(mDimension->getLevel()->m0x169C);
        auto              handle = worker->queue(*task, *(Task *)0xA32668, 1, -1);    // unknown
    }
    */

}    // namespace MC3DSPluginFramework