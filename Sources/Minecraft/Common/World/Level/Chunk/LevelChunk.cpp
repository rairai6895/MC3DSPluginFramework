#include "LevelChunk.hpp"

namespace MC3DSPluginFramework
{
    void *LevelChunk::operator new(size_t size)
    {
        return reinterpret_cast<void *(*)(size_t)>(0x15D164)(size);
    }

    void LevelChunk::operator delete(void *m)
    {
        reinterpret_cast<void (*)(void *)>(0x15D148)(m);
    }

    LevelChunk::~LevelChunk()
    {
        reinterpret_cast<LevelChunk *(*)(LevelChunk *)>(0x15CF14)(this);
    }

    BlockID LevelChunk::getBlock(const ChunkBlockPos &pos)
    {
        size_t subChunkHeight = pos.y >> 4;

        if (subChunkHeight >= mSubChunks.size())
            return BlockID::AIR;

        SubChunk *subChunk = mSubChunks[subChunkHeight].get();

        if (!subChunk)
            return BlockID::AIR;

        SubChunkBlockPos blockPos(pos);

        if (!blockPos.isInChunk())
            return BlockID::AIR;

        return subChunk->mBlocks[blockPos.index()];
    }

    DataID LevelChunk::getData(const ChunkBlockPos &pos)
    {
        size_t subChunkHeight = pos.y >> 4;

        if (subChunkHeight >= mSubChunks.size())
            return 0;

        SubChunk *subChunk = mSubChunks[subChunkHeight].get();

        if (!subChunk)
            return 0;

        SubChunkBlockPos subChunkBlockPos(pos);

        if (!subChunkBlockPos.isInChunk())
            return 0;

        return subChunk->mData.get(subChunkBlockPos.index());
    }

    // FUN_0x695C84
    BlockData LevelChunk::getBlockAndData(const ChunkBlockPos &pos)
    {
        size_t subChunkHeight = pos.y >> 4;

        if (subChunkHeight >= mSubChunks.size())
            return BlockData::AIR;

        SubChunk *subChunk = mSubChunks[subChunkHeight].get();

        if (!subChunk)
            return BlockData(BlockID::AIR);

        u16 index = SubChunkBlockPos(pos).index();
        return BlockData(subChunk->mBlocks[index], subChunk->mData.get(index));
    }

    // FUN_0x157350
    BlockEntity *LevelChunk::getBlockEntity(const ChunkBlockPos &pos)
    {
        auto it = mBlockEntities.find(pos);
        return it != mBlockEntities.end() ? it->second : nullptr;
    }

    // FUN_0x157BF0
    BlockData LevelChunk::setBlockAndData(const ChunkBlockPos &pos, BlockData block, BlockSource *region, gstd::unique_ptr<BlockEntity> te)
    {
        BlockData prev = getBlockAndData(pos);

        if (prev == block)
            return prev;

        u8 idx2D = pos.index2D();

        if (m0x900[idx2D] - 1 <= pos.y)
            m0x900[idx2D] = -999;

        SubChunkBlockPos subChunkBlockPos(pos);
        u8               subChunkHeight = pos.y >> 4;

        _createSubChunk(subChunkHeight, true);

        SubChunk *subChunk = mSubChunks.at(subChunkHeight).get();
        u16       index    = subChunkBlockPos.index();

        if (prev.id != block.id)
        {
            _removeCallbacks(pos, prev.id, block.id, region);
            subChunk->mBlocks[index] = block.id;
        }

        subChunk->mData.set(index, block.data);

        if (prev.id != block.id)
            _placeCallbacks(pos, prev.id, block.id, region, std::move(te));

        if (region)
            subChunk->mDirtyTicksCounter.touch();

        return prev;
    }

    LevelChunk::SubChunks &LevelChunk::getSubChunks()
    {
        return mSubChunks;
    }

    SubChunk *LevelChunk::getSubChunk(u8 subChunkHeight)
    {
        if (subChunkHeight < MAX_CHUNK_HEIGHT)
            return mSubChunks[subChunkHeight].get();

        return nullptr;
    }

    void LevelChunk::_createSubChunk(u8 subChunkHeight, bool p2)
    {
        reinterpret_cast<void (*)(LevelChunk *, u8, bool)>(0x15750C)(this, subChunkHeight, p2);
    }

    bool LevelChunk::tryChangeState(int from, int to)
    {
        mChunkState.compare_exchange_weak(from, to);
        return true;
    }

    // FUN_0x156C44
    void LevelChunk::changeState(int from, int to)
    {
        ASSERT(tryChangeState(from, to), "Cannot change state, when using this call the initial state should be known");
    }

    ChunkState LevelChunk::getState()
    {
        return mChunkState.load();
    }

    void LevelChunk::_placeBlockEntity(gstd::unique_ptr<BlockEntity> te)
    {
        reinterpret_cast<void (*)(LevelChunk *, gstd::unique_ptr<BlockEntity>)>(0x15870C)(this, std::move(te));
    }

    // FUN_0x15A58C
    void LevelChunk::_changeTerrainDataState(int from, int to)
    {
        ASSERT(mTerrainDataState == from, "Initial state for changeTerrainDataState is wrong!");
        mTerrainDataState = to;
    }

    // FUN_0x15718C
    void LevelChunk::_setGenerator(ChunkSource *generator)
    {
        ASSERT(mGenerator == nullptr, "Cannot set the generator on a levelChunk more than once!");
        mGenerator = generator;
    }

    void *LevelChunk::getBiome(const ChunkBlockPos &pos) const
    {
        return reinterpret_cast<void *(*)(const LevelChunk *, const ChunkBlockPos &)>(0x696604)(this, pos);
    }

    void LevelChunk::_placeBlockEntity(gstd::unique_ptr<BlockEntity> &&tileEntity)
    {
        reinterpret_cast<void (*)(LevelChunk *, gstd::unique_ptr<BlockEntity> &&)>(0x15870C)(this, std::move(tileEntity));
    }

    void LevelChunk::_removeCallbacks(const ChunkBlockPos &pos, BlockID prev, BlockID id, BlockSource *region)
    {
        reinterpret_cast<void (*)(LevelChunk *, const ChunkBlockPos &, BlockID, BlockID, BlockSource *)>(0x157E08)(this, pos, prev, id, region);
    }

    void LevelChunk::_placeCallbacks(const ChunkBlockPos &pos, BlockID prev, BlockID id, BlockSource *region, gstd::unique_ptr<BlockEntity> te)
    {
        reinterpret_cast<void (*)(LevelChunk *, const ChunkBlockPos &, BlockID, BlockID, BlockSource *, gstd::unique_ptr<BlockEntity> &&)>(0x15764C)(this, pos, prev, id, region, std::move(te));
    }

    bool LevelChunk::isBlockInChunk(const BlockPos &pos)
    {
        return reinterpret_cast<bool (*)(LevelChunk *, const BlockPos &)>(0x695BD0)(this, pos);
    }

    void *LevelChunk::getTickQueue()
    {
        return mTickQueue;
    }

    ChunkPos &LevelChunk::getChunkPos()
    {
        return mChunkPos;
    }

}    // namespace MC3DSPluginFramework