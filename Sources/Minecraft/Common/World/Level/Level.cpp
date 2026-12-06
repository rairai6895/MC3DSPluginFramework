#include "Minecraft/Common/World/Level/Level.hpp"
#include "../Entity/Player/Player.hpp"
#include "Dimension/Dimension.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"
#include "Minecraft/Common/Network/Packet/LevelEventPacket.hpp"
#include "Minecraft/Common/Network/Packet/LevelSoundEventPacket.hpp"
#include "Minecraft/Common/Network/Packet/MapInfoRequestPacket.hpp"
#include "Minecraft/Common/Thread.hpp"
#include "SavedData/MapItemSavedData.hpp"

namespace MC3DSPluginFramework
{

    WeatherState *Level::weather() const
    {
        // TODO: Dimensionの解析をしたらちゃんとした処理に変更する
        return (WeatherState *)*(u32 *)(*(u32 *)(*(u32 *)(*(u32 *)(offset(0x1F0)) + 0x8) + 0x14) + 0xD0);
    }

    u32 WeatherState::get() const
    {
        u32 res = 0;

        if (rain)
            res |= Weathers::Rain;

        if (thunder)
            res |= Weathers::Thunder;

        if (!rain && !thunder)
            res = Weathers::Clear;

        return res;
    }

    void WeatherState::set(u32 weather)
    {
        if (weather & Weathers::Clear)
        {
            rain    = 0;
            thunder = 0;
        }

        if (weather & Weathers::Rain)
            rain = 1;

        if (weather & Weathers::Thunder)
            thunder = 1;
    }

    // FUN_0x5C9740
    // +0x4C
    void Level::vFunc0x4C()
    {
        return;
    }

    // FUN_0x5CCE04
    // +0x50
    void Level::vFunc0x50()
    {
        return;
    }

    // FUN_0x5C9744
    // +0x64
    void Level::queueEntityRemoval(gstd::unique_ptr<Entity> e, bool discardingChunk)
    {
        ASSERT(e->isRemoved(), "Can't remove an entity not flagged for removal");

        removeEntityReferences(*e, discardingChunk);
        mPendingEntitiesToRemove.push_back(std::move(e));
    }

    // FUN_0x721360
    int Level::vFunc0x70()
    {
        return 0;
    }

    // FUN_0x721368
    int Level::vFunc0x74()
    {
        return 0;
    }

    // FUN_0x5C7FCC
    int Level::vFunc0x78()
    {
        return 0;
    }

    void Level::setPacketSender(LoopbackPacketSender &packetSender)
    {
        mLoopbackPacketSender = &packetSender;
    }

    // FUN_0x5CA340
    void Level::setNetEventCallback(NetEventCallback &callback)
    {
        mNetEventCallback = &callback;
    }

    gstd::vector<gstd::unique_ptr<Player>> &Level::getUsers()
    {
        return mPlayers;
    }

    // FUN_0x5C7F00
    UniqueID Level::getNewUniqueID()
    {
        ASSERT_MAIN_THREAD;
        ASSERT(!mIsClientSide, "Cannot do this on clients, you should feel bad!");

        return ++mLastUniqueID;
    }

    // FUN_0x5C8AFC
    RuntimeID Level::getNextRuntimeID()
    {
        ASSERT_MAIN_THREAD;
        ASSERT(!mIsClientSide, "Cannot do this on clients, you should feel bad!");

        return ++mLastRuntimeID;
    }

    void Level::addListener(LevelListener *listener)
    {
        reinterpret_cast<void (*)(Level *, LevelListener *)>(0x5C53F0)(this, listener);
    }

    void Level::removeListener(LevelListener *listener)
    {
        reinterpret_cast<void (*)(Level *, LevelListener *)>(0x5C7FD4)(this, listener);
    }

    void Level::addBossListener(BossEventListener *listener)
    {
        reinterpret_cast<void (*)(Level *, BossEventListener *)>(0x5CA34C)(this, listener);
    }

    void Level::removeBossListener(BossEventListener *listener)
    {
        reinterpret_cast<void (*)(Level *, BossEventListener *)>(0x5CC844)(this, listener);
    }

    // FUN_0x5C85D8
    void *Level::getLevelStorage()
    {
        ASSERT(mLevelStorage != nullptr, "Trying to access null levelStorage, use hasLevelStorage check.");
        return mLevelStorage.get();
    }

    // FUN_0x720EE0
    bool Level::hasLevelStorage()
    {
        return (bool)mLevelStorage;
    }

    // FUN_0x67CB58
    GameRules &Level::getGameRules()
    {
        return mLevelData.mGameRules;
    }

    // FUN_0x67CC00
    AdventureSettings &Level::getAdventureSettings()
    {
        return mLevelData.mAdventureSettings;
    }

    // FUN_0x73F3A8
    int Level::getSeed() const
    {
        return mLevelData.mRandomSeed;
    }

    void Level::setSeed(int set)
    {
        mLevelData.mRandomSeed = set;
    }

    const BlockPos &Level::getSpawnPos() const
    {
        return mLevelData.mSpawn;
    }

    void Level::setSpawnPos(const BlockPos &set)
    {
        mLevelData.mSpawn = set;
    }

    // FUN_0x73F3B8
    int Level::getTime()
    {
        return mLevelData.mTime;
    }

    // FUN_0x5CE60C
    void Level::setTime(int set)
    {
        mLevelData.mTime = set % 192000;
    }

    // FUN_0x73F30C
    Difficulty Level::getDifficulty() const
    {
        return mLevelData.mDifficulty;
    }

    Spawner &Level::getSpawner()
    {
        return *mMobSpawner;
    }

    HitResult &Level::getHitResult()
    {
        return mHitResult;
    }

    // FUN_0x720854
    Dimension *Level::getDimension(int id) const
    {
        auto it = mDimensions.find(id);
        return (it != mDimensions.end()) ? it->second : nullptr;
    }

    Dimension *Level::createDimension(int id)
    {
        return reinterpret_cast<Dimension *(*)(Level *, int)>(0x5C84A0)(this, id);
    }

    Random &Level::getRandom()
    {
        return mRandom;
    }

    Entity *Level::fetchEntity(u64 ID, bool getRemoved) const
    {
        return reinterpret_cast<Entity *(*)(const Level *, u64, bool)>(0x720768)(this, ID, getRemoved);
    }

    void Level::onReleaseChunk(LevelChunk &lc)
    {
        reinterpret_cast<void (*)(Level *, LevelChunk &)>(0x5C8DCC)(this, lc);
    }

    void Level::addTerrainParticle(const BlockPos &pos, BlockData block, const Vec3<float> &velocity, int unknown)
    {
        reinterpret_cast<void (*)(Level *, const BlockPos &, BlockData, const Vec3<float> &, int)>(0x5C7BA4)(this, pos, block, velocity, unknown);
    }

    // FUN_0x5C55F4
    void *Level::addParticle(int id, const Vec3<float> &pos, const Vec3<float> &velocity, int data)
    {
        constexpr int ParticleType_Terrain = 12;
        ASSERT(id != ParticleType_Terrain, "should call addTerrainParticle instead");

        for (auto listener : mListeners)
            if (void *p = listener->onAddParticle(id, pos, velocity, data))
                return p;

        return nullptr;
    }

    // FUN_0x5CF324
    void Level::playSound(int id, const Vec3<float> &pos, int p3, int p4, int p5, int p6)
    {
        for (auto listener : mListeners)
            listener->onPlaySound(id, pos, p3, p4, p5, p6);
    }

    // FUN_0x5C581C
    gstd::unique_ptr<Villages> &Level::getVillages()
    {
        return mVillages;
    }

    // FUN_0x720908
    bool Level::isClientSide()
    {
        return mIsClientSide;
    }

    bool Level::doesMapExist(UniqueID uuid)
    {
        return reinterpret_cast<bool (*)(Level *, u64)>(0x5C5DF0)(this, uuid.raw);
    }

    MapItemSavedData *Level::getMapSavedData(UniqueID uuid)
    {
        return reinterpret_cast<MapItemSavedData *(*)(Level *, u64)>(0x5C869C)(this, uuid.raw);
    }

    // FUN_0x5C9638
    MapItemSavedData *Level::createMapSavedData(UniqueID uuid)
    {
        if (uuid)
            return _createMapSavedData(uuid);

        return _createMapSavedData(getNewUniqueID());
    }

    MapItemSavedData *Level::_createMapSavedData(UniqueID uuid)
    {
        ASSERT((mMapData.find(uuid) == mMapData.end()) || mMapData.find(uuid)->second == nullptr, "Duplicate map IDs create!");

        auto it = mMapData.find(uuid);
        if (it != mMapData.end())
        {
            mMapData.erase(it);
        }

        mMapData.emplace(uuid, gstd::make_unique<MapItemSavedData>(uuid));
        MapItemSavedData *newData = mMapData[uuid].get();

        if (!mIsClientSide)
        {
            if (mLevelData.mEduLevel)
            {
                forEachPlayer([&newData](Player *player) {
                    newData->addTrackedMapEntity(player, 0);
                    return true;
                });
            }
        }

        return newData;
    }

    void Level::deleteMapData()
    {
        mMapData.clear();
    }

    // FUN_0x5C80CC
    void Level::requestMapInfo(s64 mapId)
    {
        if (!mIsClientSide)
            return;

        LocalPlayer *player = getPrimaryLocalPlayer();

        MapInfoRequestPacket packet(player->findMapSlotByUuid(mapId));
        mLoopbackPacketSender->send(packet);

        mMapData.emplace(UniqueID(mapId), gstd::make_unique<MapItemSavedData>(UniqueID(mapId)));
    }

    // FUN_0x7212A8
    LocalPlayer *Level::getPrimaryLocalPlayer()
    {
        LocalPlayer *res = nullptr;

        forEachPlayer([&res](Player *p) -> bool {
            if (p->isLocalPlayer())
            {
                res = reinterpret_cast<LocalPlayer *>(p);
                return false;
            }
            return true;
        });

        return res;
    }

    // FUN_0x5C6B6C
    void Level::forEachPlayer(std::function<bool(Player *)> callback)
    {
        for (auto player : mActivePlayers)
        {
            if (!callback(player))
                break;
        }
    }

    // FUN_0x5CC8A8
    void Level::setFinishedInitializing()
    {
        mIsFinishedInitializing = true;
    }

    // FUN_0x5C9F48
    void Level::broadcastLevelEvent(int event, const Vec3<float> &pos, int data, Player *target)
    {
        if (mIsClientSide)
            return;

        LevelEventPacket packet(event, pos, data);

        if (!target)
            mLoopbackPacketSender->send(packet);
        else
            mLoopbackPacketSender->sendBroadcast(target->mClientId, packet);
    }

    // FUN_0x5C9FD4
    void Level::broadcastSoundEvent(BlockSource &region, char type, const Vec3<float> &pos, int data, int entityType, bool isBabyMob, bool isGlobal)
    {
        if (mIsClientSide)
            return;

        LocalPlayer *player = getPrimaryLocalPlayer();
        if (player && player->getLastDimensionId() == region.getDimensionId())
        {
            for (auto *listener : mListeners)
                listener->onPlaySound(type, pos, data, entityType, isBabyMob, isGlobal);
        }

        LevelSoundEventPacket packet(type, pos, data, entityType, isBabyMob, isGlobal);

        if (!isGlobal)
            region.mDimension.sendPacketForPosition(BlockPos(pos), packet, getPrimaryLocalPlayer());
        else if (LocalPlayer *p = getPrimaryLocalPlayer())
            mLoopbackPacketSender->sendBroadcast(p->mClientId, packet);
        else
            mLoopbackPacketSender->sendBroadcast(packet);
    }

    // FUN_0x5CA958
    void Level::playSynchronizedSound(BlockSource &region, char type, const Vec3<float> &pos, int data, int entityType, bool isBabyMob, bool isGlobal)
    {
        if (mIsClientSide)
        {
            mLoopbackPacketSender->send(LevelSoundEventPacket(type, pos, data, entityType, isBabyMob, isGlobal));
            return;
        }

        broadcastSoundEvent(region, type, pos, data, entityType, isBabyMob, isGlobal);
    }

    // FUN_0x5C7E64
    bool Level::extinguishFire(BlockSource &region, const BlockPos &pos, BlockFace face)
    {
        BlockPos _neighbor = pos.neighbor(face);

        if (region.getBlock(_neighbor).isType(Block::mBlocks[(u8)BlockId::fire]))
        {
            broadcastSoundEvent(region, 0x3A, _neighbor.center(), -1, 1, false, false);
            region.removeBlock(_neighbor);
            return true;
        }

        return false;
    }

    // FUN_0x5CC7CC
    void Level::sendLevelEventPacket(BlockSource &region, int event, const Vec3<float> &pos, int data, Player *except)
    {
        if (!mIsClientSide)
            region.mDimension.sendBroadcast(LevelEventPacket(event, pos, data), except);
    }

}    // namespace MC3DSPluginFramework