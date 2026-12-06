#include "Hotbar.hpp"
#include "../../../Platform/AppPlatform.hpp"
#include "../../Game/MinecraftGame.hpp"
#include "../../Player/LocalPlayer.hpp"
#include "../../Renderer/Renderer/ShaderColor.hpp"
#include "../GuiData.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x674C70
    Hotbar::Hotbar(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y),
        ItemPane(minecraftGame),
        m0xB8(x + 8),
        m0xBC(y + 8)
    {
        FUN_00674834();
    }

    // FUN_0x674A58
    // +0xC
    void Hotbar::render(float tick)
    {
        // 背景(9スライス)
        m0x30->draw(Tessellator::instance, 0.f, 0.f);

        // スロット枠のメッシュ
        m0x34.render(Materials::ui_textured, Textures::textures_gui_spritesheet, 0, 0);

        LocalPlayer *player = HudComponent::mMinecraftGame->getPrimaryLocalPlayer();
        if (!player)
            return;

        HudComponent::mMinecraftGame->getGuiData().m0x19 = true;

        for (int i = 0; i < 9; ++i)
        {
            int slotX = m0xB8 + i * 34;
            ItemPane::render(i + 9, slotX, m0xBC, true, tick);

            ItemInstance &item = player->getSupplies().getItem(i, 0);

            if (!item.isNull())
            {
                int type = item.mItem->getCooldownType();
                if (type != -1)
                {
                    int left = player->getItemCooldownLeft(type);
                    if (left > 0)
                    {
                        int total = item.mItem->getCooldownTime();
                        ShaderColor::currentShaderColor.setColor(Color::WHITE);
                        ItemPane::renderCooldown((float)left / (float)total, i + 9, slotX, m0xBC);
                    }
                }
            }
        }
    }

    bool Hotbar::handlePointerPressed(bool isPressed)
    {
        return isPressed && HudComponent::mMinecraftGame->getGuiData().handleClick();
    }

    void Hotbar::FUN_00674834()
    {
        TextureGroup &textures = HudComponent::mMinecraftGame->getTextures();
        m0x98                  = TexturePtr(textures, ResourceLocation("textures/gui/gui", 0));
        NinePatchFactory builder(textures, ResourceLocation("textures/gui/spritesheet", 0));
        m0x30 = builder.createSymmetrical(IntRectangle(56, 160, 8, 8), 2, 2, AppPlatform::BOTTOM_SCREEN_WIDTH, 41.f);

        Tessellator &t = Tessellator::instance;
        t.begin(36);
        float x = 8;
        for (int i = 0; i < 9; ++i)
        {
            rectUV(x, 4, 33, 33, 144, 88, 0, 0, AppPlatform::DAT_0x919FB8, AppPlatform::DAT_0x919FBC);
            x += 34.f;
        }
        m0x34 = t.end(nullptr, false);
        t.clear();
    }
}    // namespace MC3DSPluginFramework