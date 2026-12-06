#pragma once

#include "../../Util/Random.hpp"
#include "../Difficulty.hpp"
#include "../Entity/Player/PlayerListEntry.hpp"
#include "../Entity/UniqueID.hpp"
#include "../Phys/HitResult.hpp"
#include "Block/BlockData.hpp"
#include "BossEventListener.hpp"
#include "LevelData.hpp"
#include "LevelListener.hpp"
#include "Minecraft/Common/Platform/AppPlatformListener.hpp"
#include "Minecraft/Helper/GameEnums.hpp"
#include "Minecraft/Helper/Structs.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include <functional>

namespace MC3DSPluginFramework
{
    enum Weathers : u32 {
        Clear   = 1 << 0,
        Rain    = 1 << 1,
        Thunder = 1 << 2,
    };

    class WeatherState
    {
    public:
        u32  get(void) const;
        void set(u32 weather);

    private:
        u32               vtable;
        u32               unk1;
        gstd::vector<u32> unk2;
        u32               unk3;
        float             unk4;    // sky?
        float             unk5;    // sky?
        float             rain;
        float             unk6;    // sky?
        float             unk7;    // sky?
        float             thunder;
    };

    class Player;
    class Entity;
    class BlockSource;
    class Spawner;
    class Villages;
    class MapItemSavedData;
    class SoundEngine;
    class LoopbackPacketSender;

    // 0x99E5D0

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\Level.cpp"
    class Level : public BlockSourceListener, public AppPlatformListener
    {
        USE_GAME_ALLOCATOR
    public:
        u32           offset(u32 offset) const { return (u32)this + offset; }
        WeatherState *weather() const;

        // FUN_0x5D0F68
        ~Level() override;

        // FUN_0x5C8760
        // +0x8
        void onSourceCreated(BlockSource &source) override;

        // FUN_0x5C9370
        // +0xC
        void onSourceDestroyed(BlockSource &source) override;

        // FUN_0x5CE734
        // +0x2C
        virtual Entity *addEntity(BlockSource &region, gstd::unique_ptr<Entity> e);

        // FUN_0x5C8358
        // +0x30
        virtual Entity *addGlobalEntity(BlockSource &region, gstd::unique_ptr<Entity> e);

        // FUN_0x5C9DD8
        // +0x34
        virtual Entity *addAutonomousEntity(BlockSource &region, gstd::unique_ptr<Entity> e);

        // FUN_0x5CEF78
        // +0x38
        virtual void addPlayer(gstd::unique_ptr<Player> p);

        // FUN_0x5C533C
        // +0x3C
        virtual gstd::unique_ptr<Entity> takeEntity(u64 ID);

        // FUN_0x5C5A8C
        // +0x40
        virtual gstd::unique_ptr<Entity> borrowEntity(u64 ID, LevelChunk *lc);

        // FUN_0x5C726C
        // +0x44
        virtual void onPlayerDeath(Player &p, const DamageSource &damageSource);

        // FUN_0x5CDDE4
        // +0x48
        virtual void tick();

        virtual void vFunc0x4C();
        virtual void vFunc0x50();

        // FUN_0x5C7620
        // +0x54
        virtual void setDifficulty(Difficulty difficulty);

        // FUN_0x5C75A8
        // +0x58
        virtual void setCommandsEnabled(bool set);

        // FUN_0x5C7020
        // +0x5C
        virtual void onNewChunkFor(Entity &e, LevelChunk &lc);

        // FUN_0x5C6BB0
        // +0x60
        virtual void onChunkLoaded(LevelChunk &lc);

        virtual void queueEntityRemoval(gstd::unique_ptr<Entity> e, bool discardingChunk);

        // FUN_0x5CC038
        // +0x68
        virtual void removeEntityReferences(Entity &e, bool discardingChunk);

        virtual void vFunc0x6C() = delete;
        virtual int  vFunc0x70();
        virtual int  vFunc0x74();
        virtual int  vFunc0x78();

    public:
        void                                    setPacketSender(LoopbackPacketSender &packetSender);
        void                                    setNetEventCallback(NetEventCallback &callback);
        gstd::vector<gstd::unique_ptr<Player>> &getUsers();

    public:
        UniqueID                    getNewUniqueID();
        RuntimeID                   getNextRuntimeID();
        void                        addListener(LevelListener *listener);
        void                        removeListener(LevelListener *listener);
        void                        addBossListener(BossEventListener *listener);
        void                        removeBossListener(BossEventListener *listener);
        void                       *getLevelStorage();
        bool                        hasLevelStorage();
        GameRules                  &getGameRules();
        AdventureSettings          &getAdventureSettings();
        int                         getSeed() const;
        void                        setSeed(int set);
        const BlockPos             &getSpawnPos() const;
        void                        setSpawnPos(const BlockPos &set);
        int                         getTime();
        void                        setTime(int set);
        Difficulty                  getDifficulty() const;
        Spawner                    &getSpawner();
        HitResult                  &getHitResult();
        Dimension                  *getDimension(int id) const;
        Dimension                  *createDimension(int id);
        Random                     &getRandom();
        Entity                     *fetchEntity(u64 ID, bool getRemoved) const;
        void                        onReleaseChunk(LevelChunk &lc);
        void                        addTerrainParticle(const BlockPos &pos, BlockData block, const Vec3<float> &velocity, int unknown);
        void                       *addParticle(int id, const Vec3<float> &pos, const Vec3<float> &velocity, int data);
        void                        playSound(int id, const Vec3<float> &pos, int p3, int p4, int p5, int p6);
        gstd::unique_ptr<Villages> &getVillages();
        bool                        isClientSide();
        bool                        doesMapExist(UniqueID uuid);
        MapItemSavedData           *getMapSavedData(UniqueID uuid);
        MapItemSavedData           *createMapSavedData(UniqueID uuid);
        MapItemSavedData           *_createMapSavedData(UniqueID uuid);
        void                        deleteMapData();
        void                        requestMapInfo(s64 mapId);
        LocalPlayer                *getPrimaryLocalPlayer();
        void                        forEachPlayer(std::function<bool(Player *)> callback);
        void                        setFinishedInitializing();
        void                        broadcastLevelEvent(int event, const Vec3<float> &pos, int data, Player *target);
        void                        broadcastSoundEvent(BlockSource &region, char type, const Vec3<float> &pos, int data, int entityType, bool isBabyMob, bool isGlobal);
        void                        playSynchronizedSound(BlockSource &region, char type, const Vec3<float> &pos, int data, int entityType, bool isBabyMob, bool isGlobal);
        bool                        extinguishFire(BlockSource &region, const BlockPos &pos, BlockFace face);
        void                        sendLevelEventPacket(BlockSource &region, int event, const Vec3<float> &pos, int data, Player *except);

    private:
        gstd::vector<gstd::unique_ptr<Player>> mPlayers;    // +0xC
        gstd::vector<Player *>                 mActivePlayers;    // +0x18
        gstd::vector<Player *>                 mSuspendedPlayers;    // +0x24
        gstd::vector<unknown_t<>>              m0x30;    // +0x30
        SoundEngine                           *mSoundEngine;    // +0x3C
        int                                    m0x40;    // +0x40
        int                                    m0x44;    // +0x44
        UniqueID mLastUniqueID                 PACKED;    // +0x48
        RuntimeID mLastRuntimeID               PACKED;    // +0x50
        gstd::multimap<UniqueID, UniqueID>     mEntities;    // +0x58
        gstd::vector<LevelListener *>          mListeners;    // +0x74
        gstd::unique_ptr<unknown_t<>>          mLevelStorage;    // +0x80
        gstd::unique_ptr<unknown_t<0x24>>      mSavedDataStorage;    // +0x84
        LevelData                              mLevelData;    // +0x88
        gstd::string                           m0x1AC;    // +0x1AC
        gstd::set<BlockSource *>               mRegions;    // +0x1B0
        void                                  *m0x1CC;    // +0x1CC
        gstd::unique_ptr<Spawner>              mMobSpawner;    // +0x1D0
        void                                  *m0x1D4;    // +0x1D4
        void                                  *mBehaviorFactory;    // +0x1D8
        void                                  *mBehaviorTreeGroup;    // +0x1DC
        gstd::multimap<int, Dimension *>       mDimensions;    // +0x1E0　
        void                                  *m0x1FC;    // +0x1FC
        gstd::vector<BossEventListener *>      mBossEventListeners;    // +0x200
        unknown_multimap_t                     m0x20C;    // +0x20C

    public:
        gstd::multimap<UUID, PlayerListEntry> mPlayerList;    // +0x228 mPlayerList

    private:
        LoopbackPacketSender                  *mLoopbackPacketSender;    // +0x244
        HitResult                              mHitResult;    // +0x248
        int                                    m0x26C;    // +0x26C
        int                                    m0x270;    // +0x270
        int                                    m0x274;    // +0x274
        int                                    m0x278;    // +0x278
        int                                    m0x27C;    // +0x27C
        int                                    m0x280;    // +0x280
        int                                    m0x284;    // +0x284
        int                                    m0x288;    // +0x288
        int                                    m0x28C;    // +0x28C
        Random                                 mRandom;    // +0x290
        Random                                 mRandom2;    // +0xC64
        NetEventCallback                      *mNetEventCallback;    // +0x1638
        gstd::vector<gstd::unique_ptr<Entity>> mPendingEntitiesToRemove;    // +0x163C
        int                                    m0x1648;    // +0x1648
        gstd::vector<unknown_t<>>              m0x164C;    // +0x164C
        gstd::vector<unknown_t<>>              m0x1658;    // +0x1658
        gstd::vector<unknown_t<>>              m0x1664;    // +0x1664
        gstd::unique_ptr<Villages>             mVillages;    // +0x1670
        bool                                   mIsClientSide;    // +0x1674
        bool                                   mIsExporting;    // +0x1675
        int                                    m0x1678;    // +0x1678
        int                                    m0x167C;    // +0x167C
        int                                    m0x1680;    // +0x1680
        int                                    m0x1684;    // +0x1684
        int                                    m0x1688;    // +0x1688
        int                                    m0x168C;    // +0x168C
        int                                    m0x1690;    // +0x1690
        int                                    m0x1694;    // +0x1694
        int                                    m0x1698;    // +0x1698

    public:
        int m0x169C;    // +0x169C

    private:
        int                                                          m0x16A0;    // +0x16A0
        int                                                          m0x16A4;    // +0x16A4
        int                                                          m0x16A8;    // +0x16A8
        int                                                          m0x16AC;    // +0x16AC
        gstd::string                                                 mSaveDataFolder;    // +0x16B0
        gstd::vector<unknown_t<>>                                    m0x16B4;    // +0x16B4
        int                                                          m0x16C0;    // +0x16C0
        unknown_map_t                                                m0x16C4;    // +0x16C4
        gstd::multimap<UniqueID, gstd::unique_ptr<MapItemSavedData>> mMapData;    // +0x16E0

        u8    m0x16FC;    // +0x16FC
        void *m0x1700;    // +0x1700
        void *m0x1704;    // +0x1704
        int   m0x1708;    // +0x1708
        int   m0x170C;    // +0x170C
        int   m0x1710;    // +0x1710
        bool  mIsFinishedInitializing;    // +0x1714
        int   m0x1718;    // +0x1718
        int   m0x171C;    // +0x171C
        int   m0x1720;    // +0x1720
        int   m0x1724;    // +0x1724
        int   m0x1728;    // +0x1728
        int   m0x172C;    // +0x172C
        int   m0x1730;    // +0x1730
        int   m0x1734;    // +0x1734

    public:
        int m0x1738;    // +0x1738

    private:
        int m0x173C;    // +0x173C

        // ResourceLoader型で扱ってるかも？
        void                *m0x1740;    // +0x1740
        ResourcePackManager *mResourcePackManager;    // +0x1744
        unknown_t<0x24>     *m0x1748;    // +0x1748

        gstd::map<gstd::string, unknown_t<0x10> *> m0x174C;    // +0x174C
    };
}    // namespace MC3DSPluginFramework