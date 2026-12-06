#include "ArmorGage_Fix.hpp"
#include "../GuiData.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"

namespace MC3DSPluginFramework
{
    ArmorGage_Fix::ArmorGage_Fix(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y),
        mPrevArmorValue(-1)
    {
    }

    void ArmorGage_Fix::tick()
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();
        if (player && !player->isCreative())
        {
            int armorValue = player->getArmorValue();

            if (mPrevArmorValue != armorValue)
            {
                update(armorValue);
            }
        }
    }

    void ArmorGage_Fix::render(float tick)
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();

        if (player && !player->isCreative() && !mVertex.empty())
            HudComponent::render(mMinecraftGame->getGuiData().getIcons(), mVertex);
    }

    void ArmorGage_Fix::update(int armorValue)
    {
        mPrevArmorValue = armorValue;

        mVertex.clear();

        if (mPrevArmorValue == 0)
            return;

        mVertex.reserve(10);

        for (int i = 0; i < 10; ++i)
        {
            int threshold = (i * 2) + 1;

            int row = i / 10;
            int col = i % 10;

            int iconX = mX + col * 17;
            int iconY = mY + row * 20;

            int idx = 0;

            if (mPrevArmorValue > threshold)
            {
                idx = 0;
            }
            else if (mPrevArmorValue == threshold)
            {
                idx = 1;
            }
            else
            {
                if (threshold > 20)
                    continue;

                idx = 2;
            }

            Vertex *gvertex = reinterpret_cast<Vertex *>(0x919B14);
            Vertex  vertex  = gvertex[idx];
            vertex.pos.mX   = iconX;
            vertex.pos.mY   = iconY;

            mVertex.push_back(vertex);
        }
    }
}    // namespace MC3DSPluginFramework