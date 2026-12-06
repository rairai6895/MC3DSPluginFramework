#include "ArmorGage.hpp"
#include "../GuiData.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"

namespace MC3DSPluginFramework
{
    ArmorGage::ArmorGage(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y),
        mPrevAbsorption(-1.f),
        mPrevArmorValue(-1),
        mPrevHealth(-1)
    {
    }

    // FUN_0x653E54
    // +0x8
    void ArmorGage::tick()
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();
        if (player && !player->isCreative())
        {
            float absorption = player->getAttributeInstance(Attribute::Absorption).getValue(2);
            float health     = player->getAttributeInstance(Attribute::Health).getValue(1);
            int   armorValue = player->getArmorValue();

            if (mPrevAbsorption != absorption || mPrevArmorValue != armorValue || mPrevHealth != health)
            {
                update(armorValue, health, absorption);
            }
        }
    }

    // FUN_0x653F24
    // +0xC
    void ArmorGage::render(float tick)
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();

        if (player && !player->isCreative() && !mVertex.empty())
            HudComponent::render(mMinecraftGame->getGuiData().getIcons(), mVertex);
    }

    // FUN_0x653F80
    void ArmorGage::update(int armorValue, int health, float absorption)
    {
        mPrevAbsorption = absorption;
        mPrevArmorValue = armorValue;
        mPrevHealth     = health;

        mVertex.clear();

        if (mPrevArmorValue == 0)
            return;

        int iconCount = (int)std::ceil(mPrevHealth + mPrevAbsorption) / 2;
        mVertex.reserve(iconCount);

        for (int i = 0; i < iconCount; ++i)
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