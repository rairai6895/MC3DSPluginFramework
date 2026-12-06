#pragma once

#include "Minecraft/Common/World/Level/BlockPos.hpp"
#include "Minecraft/Helper/GameEnums.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/gstd/gstd_chrono.hpp"

namespace MC3DSPluginFramework
{
    class Level;
    class Entity;
    class Player;
    class Block;
    class LoopbackPacketSender;

    class GameMode
    {
        USE_GAME_ALLOCATOR
    public:
        virtual ~GameMode();

        virtual bool startDestroyBlock(Player &player, const BlockPos &pos, BlockFace face, bool *destroyedBlock);
        virtual bool destroyBlock(Player &player, const BlockPos &pos, BlockFace face);

        // FUN_0x650354
        // +0x10
        virtual void continueDestroyBlock(Player &player, const BlockPos &pos, BlockFace face);

        virtual void stopDestroyBlock(Player &player);
        virtual void startBuildBlock(Player &player, const BlockPos &pos, BlockFace face);

        // FUN_0x64F6F0
        // +0x1C
        virtual void buildBlock(Player &player, const BlockPos &pos, BlockFace face);

        virtual void  continueBuildBlock(Player &player, const BlockPos &pos, BlockFace face);
        virtual void  stopBuildBlock();
        virtual void  tick();
        virtual float getPickRange(Player *player, int *controltype, bool isVR);

        // FUN_0x650BB0
        // +0x30
        virtual void useItem();

        // FUN_0x650CD0
        // +0x34
        virtual void useItemOn();

        // FUN_0x606CB4
        // +0x38
        virtual void interact(Player &player, Entity &target);

        virtual void attack(Player &player, Entity &target);

        // FUN_0x64FCA8
        // +0x40
        virtual void releaseUsingItem();

        virtual void setTrialMode(bool set);
        virtual bool isInTrialMode() = delete;    // +0x48

    public:
        bool _creativeDestroyBlock(Player &player, const BlockPos &pos, BlockFace face);
        bool _destroyBlockInternal(Player &player, const BlockPos &pos, BlockFace face);

        float getDestroyRate(Player &player, const Block &block);

        // FUN_0x1C99C0
        static gstd::string toString(GameModes mode)
        {
            switch (mode)
            {
                default: return "Survival";
                case GameModes::Survival: return "Survival";
                case GameModes::Creative: return "Creative";
                case GameModes::Adventure: return "Adventure";
            }
        }

    private:
        //  恐らくCreativeModeにはメンバ変数やオーバーライドがないから最適化で純粋なGameModeオブジェクトとして作成されている
        //  0x9D04A4

        using Clock = gstd::chrono::steady_clock;

        LoopbackPacketSender *mLoopbackPacketSender;    // +0x4
        Level                *mLevel;    // +0x8
        BlockPos              mDestroyBlockPos;    // +0xC
        float                 mPrevDestroyProgress;    // +0x18
        float                 mDestroyProgress;    // +0x1C
        double                mLastDestroyTime;    // +0x20
        bool                  mInfiniteRange;    // +0x28
        Clock::time_point     mNextBuildTime;    // +0x30
        Clock::time_point     mNextDestroyTime;    // +0x38
        Clock::time_point     m0x40;    // +0x40
        Clock::duration       mDestroyDelay;    // +0x48
        Clock::duration       mBuildDelay;    // +0x50
        Clock::time_point     m0x58;    // +0x58
    };
}    // namespace MC3DSPluginFramework