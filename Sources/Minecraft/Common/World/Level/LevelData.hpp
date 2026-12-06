#pragma once

#include "../Difficulty.hpp"
#include "Minecraft/Common/NBT/CompoundTag.hpp"
#include "Storage/GameRules.hpp"

namespace MC3DSPluginFramework
{
    struct AdventureSettings
    {
        bool mNoPvM;    // +0x0
        bool mNoMvP;    // +0x1
        bool mImmutableWorld;    // +0x2
        bool m0x3;
        bool m0x4;
        bool m0x5;
        bool m0x6;
        bool m0x7;
    };

    class LevelData
    {
    public:
        AdventureSettings mAdventureSettings;    // +0x0
        GameRules         mGameRules;    // +0x8
        gstd::string      mLevelName;    // +0x24
        int               mStorageVersion;    // +0x28
        int               mNetworkVersion;    // +0x2C
        u64 mCurrentTick  PACKED;    // +0x30
        int               mRandomSeed;    // +0x38
        BlockPos          mSpawn;    // +0x3C
        int               mSpawnRotX;    // +0x48
        int               mSpawnRotY;    // +0x4C
        BlockPos          mLimitedWorldOrigin;    // +0x50
        int               mTime;    // +0x5C
        int               mLastPlayed;    // +0x60
        CompoundTag       mPlayerTag;    //+0x64
        CompoundTag       mFixedInventoryTag;    //+0x84
        unknown_t<0x64>  *mFixedInventoryItems;    // +0xA4
        float             mRainLevel;    // +0xA8
        int               mRainTime;    // +0xAC
        float             mLightningLevel;    // +0xB0
        int               mLightningTime;    // +0xB4
        int               mLastOpenedWithVersion1;    // +0xB8
        int               mLastOpenedWithVersion2;    // +0xBC
        int               mLastOpenedWithVersion3;    // +0xC0
        int               mLastOpenedWithVersion4;    // +0xC4
        int               mGameType;    // +0xC8
        Difficulty        mDifficulty;    // +0xCC
        u8                mForceGameType;    // +0xD0
        u8                mSpawnMobs;    // +0xD1
        int               mDayCycleStopTime;    // +0xD4
        u8                mLevelSize;    // +0xD8
        int               mGenerator;    // +0xDC
        int               mWorldStartCount;    // +0xE0
        u8                mHasBeenLoadedInCreative;    // +0xE4
        bool              mEduLevel;    // +0xE5
        bool              mAchievementsDisabled;    // +0xE6
        int               mPackID;    // +0xE8
        bool              mMultiplayerGame;    // +0xEC
        bool              mLANBroadcast;    // +0xED
        bool              mXBLBroadcast;    // +0xEE
        bool              mCommandsEnabled;    // +0xEF
        bool              mTexturePacksRequired;    // +0xF0
        gstd::string      mTemplate;    // +0xF4
        int               mTemplateSize;    // +0xF8
        int               mForcedMansionX;    // +0xFC
        int               mForcedMansionZ;    // +0x100
        unknown_map_t     m0x104;    // +0x104
        u8                mStructuresForceGeneratedAttempte;    // +0x120
    };
}    // namespace MC3DSPluginFramework