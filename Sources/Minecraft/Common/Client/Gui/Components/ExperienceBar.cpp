#include "ExperienceBar.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"

namespace MC3DSPluginFramework
{
    ExperienceBar::ExperienceBar(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y),
        mPrev(-1.f) {}

    // FUN_0x21E4A8
    // +0x8
    void ExperienceBar::tick()
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();
        if (!player || player->isCreative())
            return;

        float exp = std::clamp(player->getExperience(), 0.f, 1.f);

        if (mPrev != exp)
        {
            mPrev = exp;

            mVertex.clear();
            mVertex.reserve(2);

            int baseX    = mX - 182;
            int expWidth = exp * 182.f;

            Vertex *g = reinterpret_cast<Vertex *>(0x919BF4);

            Vertex vertex;
            vertex.pos.mX      = baseX + (expWidth * 2);
            vertex.pos.mY      = mY;
            vertex.pos.mWidth  = expWidth;
            vertex.pos.mHeight = g->pos.mHeight;

            vertex.uv.mWidth  = 182 - expWidth;
            vertex.uv.mX      = vertex.uv.mWidth * 2;
            vertex.uv.mY      = g->uv.mY;
            vertex.uv.mHeight = g->uv.mHeight;

            mVertex.push_back(vertex);

            vertex.pos.mX      = baseX;
            vertex.pos.mY      = mY;
            vertex.pos.mWidth  = expWidth;
            vertex.pos.mHeight = g[1].pos.mHeight;

            vertex.uv.mX      = expWidth * 2;
            vertex.uv.mWidth  = expWidth;
            vertex.uv.mY      = g[1].uv.mY;
            vertex.uv.mHeight = g[1].uv.mHeight;

            mVertex.push_back(vertex);
        }
    }

    // FUN_0x21E52C
    // +0xC
    void ExperienceBar::render(float tick)
    {
        reinterpret_cast<void (*)(ExperienceBar *, float)>(0x21E52C)(this, tick);
    }
}    // namespace MC3DSPluginFramework