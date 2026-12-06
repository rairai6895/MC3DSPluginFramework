#pragma once

#include "../BlockPos.hpp"
#include "../BlockSource.hpp"
#include "../ChunkBlockPos.hpp"
#include "../SubChunkBlockPos.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "SubChunk.hpp"

namespace MC3DSPluginFramework
{
    class Level;
    class BlockSource;
    class BlockEntity;

    /*
    class AtomicState
    {
    public:
        // FUN_0x108FA0
        bool tryChangeState(int32_t &from, int32_t to)
        {
            int32_t stateValue;

            do
            {
                stateValue = __ldrex(&mState);
                if (from != stateValue)
                {
                    from = stateValue;
                    return false;
                }
            } while (__strex(&mState, to));

            return true;
        }

        int32_t get()
        {
            return mState;
        }

    private:
        int32_t mState;
    };
    */

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\chunk\\LevelChunk.cpp"
    class LevelChunk
    {
    public:
        static constexpr ChunkState ChunkState_Generated     = 2;
        static constexpr ChunkState ChunkState_NeedsLighting = 4;
        static constexpr ChunkState ChunkState_Loaded        = 6;

    public:
        static constexpr int MAX_CHUNK_HEIGHT = 128 / 16;

        using SubChunks = gstd::static_vector<gstd::unique_ptr<SubChunk>, MAX_CHUNK_HEIGHT>;

        void *operator new(size_t size);
        void  operator delete(void *m);

        ~LevelChunk();

        BlockID      getBlock(const ChunkBlockPos &pos);
        DataID       getData(const ChunkBlockPos &pos);
        BlockData    getBlockAndData(const ChunkBlockPos &pos);
        BlockEntity *getBlockEntity(const ChunkBlockPos &pos);

        BlockData setBlockAndData(const ChunkBlockPos &pos, BlockData block, BlockSource *region, gstd::unique_ptr<BlockEntity> te);

        SubChunks &getSubChunks();
        SubChunk  *getSubChunk(u8 subChunkHeight);
        void       _createSubChunk(u8 subChunkHeight, bool p2);

        bool       tryChangeState(int from, int to);
        void       changeState(int from, int to);
        ChunkState getState();
        void       _placeBlockEntity(gstd::unique_ptr<BlockEntity> te);
        void       _changeTerrainDataState(int from, int to);
        void       _setGenerator(ChunkSource *generator);
        void      *getBiome(const ChunkBlockPos &pos) const;

        void      _placeBlockEntity(gstd::unique_ptr<BlockEntity> &&tileEntity);
        void      _removeCallbacks(const ChunkBlockPos &pos, BlockID prev, BlockID id, BlockSource *region);
        void      _placeCallbacks(const ChunkBlockPos &pos, BlockID prev, BlockID id, BlockSource *region, gstd::unique_ptr<BlockEntity> te);
        bool      isBlockInChunk(const BlockPos &pos);
        void     *getTickQueue();
        ChunkPos &getChunkPos();

    private:
        Level     *mLevel;    // +0x0
        Dimension *mDimention;    // +0x4
        BlockPos   mStart;    // +0x8
        BlockPos   mEnd;    // +0x14
        ChunkPos   mChunkPos;    // +0x20

    public:
        u8 m0x28;

    public:
        ChunkSource                                 *mGenerator;    // +0x2C
        int                                          m0x30;
        gstd::string                                 m0x34;
        std::atomic<ChunkState>                      mChunkState;    // +0x38
        TerrainDataState                             mTerrainDataState;    // +0x3C
        int                                          m0x40;
        int                                          m0x44;
        int                                          m0x48;
        int                                          m0x4C;
        int                                          m0x50;
        int                                          m0x54;
        void                                        *mTickQueue;    // +0x58
        SubChunks                                    mSubChunks;    // +0x5C
        u8                                           m0x80[16 * 16];
        int                                          m0x180[16 * 16];
        u16                                          m0x580[16 * 16];
        unknown_map_t                                m0x780;
        u8                                           m0x79C[16 * 16];
        u8                                           mFinalized;    // +0x89C
        DirtyTicksCounter                            m0x8A0[5];
        gstd::static_vector<DirtyTicksCounter *, 13> mDirtyTickCounters;    // +0x8C8
        u16                                          m0x900[16 * 16];
        unknown_vector_t                             m0xB00;
        gstd::map<ChunkBlockPos, BlockEntity *>      mBlockEntities;    // +0xB0C
        unknown_map_t                                m0xB28;
        Brightness                                   mBrightness;    // +0xB44
        //...
    };
}    // namespace MC3DSPluginFramework