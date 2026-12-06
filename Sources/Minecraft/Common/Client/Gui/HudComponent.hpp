#pragma once

#include "GuiComponent.hpp"
#include "IntRectangle.hpp"

namespace MC3DSPluginFramework
{
    class HudComponent : public GuiComponent
    {
        USE_GAME_ALLOCATOR
    public:
        HudComponent(MinecraftGame *minecraftGame, int x, int y);
        ~HudComponent() override = default;
        virtual void tick();
        virtual void render(float tick) = 0;
        virtual void vFunc0x10()        = delete;
        virtual void vFunc0x14()        = delete;

    protected:
        // 0x9B6510

        struct Vertex
        {
            IntRectangle pos;
            IntRectangle uv;
        };

        void render(TexturePtr &texp, const gstd::vector<Vertex> &uvs);

        MinecraftGame       *mMinecraftGame;    // +0x4
        int                  mX;    // +0x8
        int                  mY;    // +0xC
        int                  mTick;    // +0x10
        gstd::vector<Vertex> mVertex;    // +0x14
    };
}    // namespace MC3DSPluginFramework