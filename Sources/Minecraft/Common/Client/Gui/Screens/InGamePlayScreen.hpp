#pragma once

#include "Screen.hpp"

namespace MC3DSPluginFramework
{
    class LevelRenderer;
    class Entity;
    class Player;
    class FrustumData;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\gui\\screens\\InGamePlayScreen.cpp"
    class InGamePlayScreen : public Screen
    {
    public:
        ~InGamePlayScreen() override;

        void _init(int width, int height) override;
        void onFocusGained() override;

        // FUN_0x31EC84
        // +0x3C
        void tick(int p1, int p2) override;

        // FUN_0x31CFA4
        // +0x44
        void applyInput(float p1) override;

        // FUN_0x31D4E4
        // +0x48
        void preRenderUpdate(RenderGraphContext &) override;

        // FUN_0x31FAEC
        // +0x4C
        void render(ScreenContext &) override;

        // FUN_0x31D764
        // +0x50
        void postRenderUpdate() override;

        gstd::string getName() override;

        virtual void _renderLevelPrep(ScreenContext &, LevelRenderer &, Entity &);
        virtual void _renderLevel(ScreenContext &);
        virtual void _preLevelRender(ScreenContext &);
        virtual void _postLevelRender(ScreenContext &);
        virtual bool _shouldRenderFirstPersonObjects(LevelRenderer &) const;
        virtual void _renderedFramedItems(ScreenContext &, LevelRenderer &, Entity &);
        virtual void _updateFreeformPickDirection(float, Vec3<float> &, Vec3<float> &);
        virtual void _saveMatrices();
        virtual void _renderFirstPerson3DObjects(LevelRenderer &, float);
        virtual void _renderTransparentFirstPerson3DObjects(LevelRenderer &, float);
        virtual void _renderItemInHand(Player &, bool, float);
        virtual int  _shouldClipLiquids() const;
        virtual int  _getThirdPersonSetting() = delete;
        virtual int  _isHoloViewer() const    = delete;
        virtual void _prepareCuller(FrustumData &, FrustumData &);
        virtual void _localPlayerTurned(float);
        virtual void _getPickRange();
        virtual int  _shouldPushHUD() = delete;
        virtual void _updateInGameCursor();

    private:
    };
}    // namespace MC3DSPluginFramework