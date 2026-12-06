#pragma once

#include "../Components/AchievementToast.hpp"
#include "../Components/ArmorGage.hpp"
#include "../Components/BossHealthBar.hpp"
#include "../Components/Crosshair.hpp"
#include "../Components/ExperienceBar.hpp"
#include "../Components/HealthGage.hpp"
#include "../Components/HorseJumpGage.hpp"
#include "../Components/Hotbar.hpp"
#include "../Components/HudButton.hpp"
#include "../Components/HungerGage.hpp"
#include "../Components/OxygenGage.hpp"
#include "../Components/RideEntityHealth.hpp"
#include "../Components/ToolTip.hpp"
#include "Screen.hpp"

namespace MC3DSPluginFramework
{
    class HudScreen : public Screen
    {
        USE_GAME_ALLOCATOR
    public:
        HudScreen(MinecraftGame *minecraftGame, ClientInstance *clientInstance);
        ~HudScreen() override;

        void         tick() override;
        void         handlePointerPressed(bool isPressed) override;
        bool         absorbsInput() override;
        bool         isModal() override;
        bool         isShowingMenu() const override;
        bool         shouldStealMouse() override;
        bool         renderOnlyWhenTopMost() override;
        gstd::string getName() override;
        void         render(int touchX, int touchY, int useScreen, float tick) override;
        void         setupComponents() override;
        void         _buttonClicked(BaseButton &button) override;

        void updateItemToolTip();
        void updateItemToolTip_Fix();

        void createInventoryButton();
        void createCraftingMenuButton();
        void createPauseButton();
        void renderTop(float tick);
        void renderBottom(int touchX, int touchY, float tick);

        void renderMap();
        void renderNether(LocalPlayer *player);
        void renderStructure(LocalPlayer *player, int map_index);
        void _renderMap(LocalPlayer *player, int map_index);
        void FUN_00675488();
        void FUN_00675e5c();

    private:
        // 0x9D4718

        gstd::unique_ptr<HealthGage>       mHealthGage;    // +0x90
        gstd::unique_ptr<ArmorGage>        mArmorGage;    // +0x94
        gstd::unique_ptr<HungerGage>       mHungerGage;    // +0x98
        gstd::unique_ptr<OxygenGage>       mOxygenGage;    // +0x9C
        gstd::unique_ptr<ExperienceBar>    mExperienceBar;    // +0xA0
        gstd::unique_ptr<RideEntityHealth> mRideEntityHealth;    // +0xA4
        gstd::unique_ptr<HorseJumpGage>    mHorseJumpGage;    // +0xA8
        gstd::unique_ptr<Crosshair>        mCrosshair;    // +0xAC
        gstd::unique_ptr<Hotbar>           mHotbar;    // +0xB0
        gstd::unique_ptr<BossHealthBar>    mBossHealthBar;    // +0xB4
        int                                mWaitRendering;    // +0xB8
        BoxedPtr::Shared<HudButton>        mInventoryButton;    // +0xBC
        BoxedPtr::Shared<HudButton>        mCraftingMenuButton;    // +0xC4
        BoxedPtr::Shared<HudButton>        mPauseButton;    // +0xCC
        gstd::unique_ptr<Sprite>           mMinimapBg;    // +0xD4
        gstd::unique_ptr<Sprite>           m0xD8[32];    // +0xD8
        gstd::unique_ptr<Sprite>           mMinimapBg_Nether;    // +0x158
        Mesh                               m0x15C;    // +0x15C
        MaterialPtr                        m0x1C0;    // +0x1C0
        TexturePtr                         m0x1CC;    // +0x1CC
        int                                m0x1EC;    // +0x1EC
        int                                m0x1F0;    // +0x1F0
        char                               m0x1F4;    // +0x1F4
        gstd::unique_ptr<ToolTip>          mToolTip;    // +0x1F8
        gstd::unique_ptr<AchievementToast> mAchievementToast;    // +0x1FC
        BlockPos                           mPrevPos;    // +0x200
        u8                                 m0x20C;    // +0x20C
        u8                                 m0x20D;    // +0x20D
        TexturePtr                         mEffectIcons;    // +0x210
        gstd::vector<gstd::string>         m0x230;    // +0x230
    };
}    // namespace MC3DSPluginFramework