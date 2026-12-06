#pragma once

#include "../Phys/Bounds.hpp"
#include "Block/BlockData.hpp"
#include "ChunkPos.hpp"
#include "Dimension/Dimension.hpp"
#include "LevelListener.hpp"
#include "Minecraft/Common/Thread.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class Entity;
    class Level;
    class Block;
    class LevelChunk;
    class BlockEntity;
    class Dimension;
    class ChunkSource;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\BlockSource.cpp"
    class BlockSource
    {
        USE_GAME_ALLOCATOR
    public:
        virtual ~BlockSource();

        Level     &getLevel() const;
        Dimension &getDimension() const;
        int        getDimensionId() const;

        void       *getTickQueue(const BlockPos &pos);
        LevelChunk *getLevelChunk(const ChunkPos &pos);
        LevelChunk *getLevelChunk(const BlockPos &pos);

        void addListener(BlockSourceListener *listener);
        void removeListener(BlockSourceListener *listener);

        void neighborChanged(const BlockPos &pos);
        void updateNeighborsAt(const BlockPos &pos);

        void fireBlockChanged(const BlockPos &pos, BlockData block, BlockData prev, char updateFlags, Entity *changer);
        void blockChanged(const BlockPos &pos, BlockData block, BlockData prev, char updateFlags, Entity *changer);

        void fireBlockEvent(int x, int y, int z, int p4, int p5);
        void blockEvent(int x, int y, int z, int p4, int p5);
        void blockEvent(const BlockPos &pos, int p2, int p3);

        void fireAreaChanged(const BlockPos &min, const BlockPos &max);
        void fireBrightnessChanged(const BlockPos &pos);

        BlockID   getBlockId(const BlockPos &pos);
        BlockData getBlockAndData(const BlockPos &pos);

        Block &getBlock(const BlockPos &pos);
        Block &getBlock(int x, int y, int z);

        BlockEntity *getBlockEntity(const BlockPos &pos);
        BlockEntity *getBlockEntity(int x, int y, int z);

        bool setBlockAndData(const BlockPos &pos, BlockData block, char updateFlags, Entity *placer, gstd::unique_ptr<BlockEntity> te);
        bool setBlockAndData(const BlockPos &pos, BlockData block, char updateFlags, Entity *placer);
        bool setBlockAndData(const BlockPos &pos, BlockID id, DataID data, char updateFlags, Entity *placer);

        void removeBlock(const BlockPos &pos);

        int getAllocatedHeight(const BlockPos &pos);

        bool isEmptyBlock(const BlockPos &pos);
        bool isEmptyBlock(int x, int y, int z);
        bool isTransparent(const BlockPos &pos);

        bool hasChunkAt(const Bounds &bounds);
        bool hasChunkAt(const BlockPos &pos, int r);

        bool checkBlockDestroyPermissions(Player &player, const BlockPos &pos, const ItemInstance &item, bool generateParticle);

    private:
        // 0x999A6C

        gstd::thread::id mOwnerThreadId;    // +0x4
        bool             mAllowUnpopulatedChunks;    // +0x8
        bool             mPublicSource;    // +0x9
        Level           &mLevel;    // +0xC
        ChunkSource     &mChunkSource;    // +0x10

    public:
        Dimension &mDimension;    // +0x14

    private:
        u16                                 mMaxHeight;    // +0x18
        BlockPos                            m0x1C;    // +0x1C
        gstd::vector<BlockSourceListener *> mListeners;    // +0x28
        LevelChunk                         *mLastAccessChunk;    // +0x34
        void                               *mTickQueue;    // +0x38
        u8                                  m0x3C;    // +0x3C
        u8                                  m0x3D;    // +0x3D
        gstd::vector<Entity *>              mEntities;    // +0x40
        gstd::vector<AABB>                  m0x4C;    // +0x4C
    };
}    // namespace MC3DSPluginFramework