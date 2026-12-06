#include "ItemPane.hpp"
#include "../../Game/MinecraftGame.hpp"
#include "../../Player/LocalPlayer.hpp"
#include "../../Renderer/Entity/ItemRenderer.hpp"
#include "../GuiData.hpp"
#include "Minecraft/Common/Client/Renderer/Renderer/ShaderColor.hpp"
#include "Minecraft/Common/Platform/AppPlatform.hpp"
#include "Minecraft/Common/Platform/time.hpp"
#include "Minecraft/Common/World/Item/ItemInstance.hpp"

namespace MC3DSPluginFramework
{
    ItemPane::ItemPane(MinecraftGame *minecraftGame) :
        mMinecraftGame(minecraftGame)
    {
        NinePatchFactory builder(mMinecraftGame->getTextures(), ResourceLocation("textures/gui/spritesheet", 0));
        m0x4 = builder.createSymmetrical(IntRectangle(72, 140, 12, 12), 3, 3, 35.f, 35.f);
        m0x8 = builder.createSymmetrical(IntRectangle(72, 128, 12, 12), 3, 3, 35.f, 35.f);
    }

    // FUN_0x1ED6F0
    void ItemPane::renderCooldown(float scale, int slot, int x, int y)
    {
        if (scale <= 0.f || !(scale > 0.0f))
            return;

        int x1 = x + 1;
        int y1 = y + 32 - std::ceil(scale * 31.f);
        int x2 = x + 32;
        int y2 = y + 32;
        GuiComponent::getInstance().fill(x1, y1, x2, y2, Color::WHITE);
    }

    // FUN_0x1ED78C
    void ItemPane::renderHoldProgress(int slot, int x, int y, float tick)
    {
        GuiData &gui = mMinecraftGame->getGuiData();

        SelectedSlot holdSlot = gui.getHoldSlot();
        if (slot != holdSlot.mIndex)
            return;

        LocalPlayer  *player = mMinecraftGame->getPrimaryLocalPlayer();
        ItemInstance &item   = player->getSupplies().getItem(slot, 0);

        if (!item.isNull())
        {
            float maxTicks = AppPlatform::DAT_0x919FAC;
            int   h        = (gui.m0xDC + tick) * 33.f / maxTicks;

            if (gui.m0xDC >= 3)
                ShaderColor::currentShaderColor.setColor(Color(0.f, 1.f, 0.f, 1.f));

            int x1 = x + 1;
            int y1 = y - h + 32;
            int x2 = x + 32;
            int y2 = y + 32;
            GuiComponent::getInstance().fill(x1, y1, x2, y2, Color(0.f, 1.f, 0.f, 128.f / 255.f));
            ShaderColor::currentShaderColor.setColor(Color::WHITE);
        }
    }

    // FUN_001ed3c8
    void ItemPane::highlight(int slot, int x, int y)
    {
        GuiData &gui = mMinecraftGame->getGuiData();

        // *(float *)0xAC7A84
        if (gui.m0x28 == slot)
        {    // 脈動対象のスロット
            float elapsed = (float)getTimeS() - (float)gui.m0x30;
            if (elapsed <= 0.2f)
            {
                u32 alpha = (u32)(81.f - *(float *)(0xAC7A84 + ((u32)(16384.f + elapsed * 62.800003f * *(float *)0x91C5A8) & 0xFFFFU) * 4) * 80.f) * 0x1000000 + 0xFFFFFF;

                Color c(1, 1, 1, (alpha >> 24) / 255.f);
                GuiComponent::getInstance().fill(x + 1, y + 1, x + 32, y + 32, c);
            }
        }
        ShaderColor::currentShaderColor.setColor(Color::WHITE);
    }

    // FUN_0x1ED600
    void ItemPane::renderDurability(int slot, int x, int y, bool inBatch)
    {
        ItemInstance &item = mMinecraftGame->getPrimaryLocalPlayer()->getSupplies().getItem(slot, 0);

        if (item.isNull())
            return;

        Tessellator &t = Tessellator::instance;
        if (!inBatch)
            t.beginOverride();

        ItemRenderer::getInstance().renderDurabilityBar(x, y, item, 2);

        if (!inBatch)
        {
            MaterialPtr &mat = GuiComponent::getInstance().getMaterialPtr(2);
            t.endOverrideAndDraw(mat, mMinecraftGame->getGuiData().m0x314);
        }
    }

    // FUN_0x1ED0E4
    void ItemPane::renderCountText(const ItemInstance &item, int x, int y, int count)
    {
        if (item.isNull() || item.mCount <= 1)
            return;

        char buf[8] = {};
        GuiData::itemCountItoa(buf, count);

        Font &font = mMinecraftGame->getDefaultFont();

        Color color = (item.mCount == 0)
            ? Color(0.8f, 0.8f, 0.8f, 0.37647063f)    // 204/255, 96/255(到達しない分岐)
            : Color::WHITE;

        gstd::string text(buf);
        int          w = font.getTextWidth(text, false, 1.f);
        font.drawWithShadow(text, (float)(x - w + 29), (float)(y + 20), 1.f, color, false, 0);
    }

    // FUN_0x1ED2B8
    void ItemPane::renderCount(int slot, int x, int y, int count)
    {
        ItemInstance &item = mMinecraftGame->getPrimaryLocalPlayer()->getSupplies().getItem(slot, 0);
        if (!item.isNull())
            renderCountText(item, x, y, count);
    }

    // FUN_0x1ECCF0
    void ItemPane::render(int slot, int x, int y, bool drawSelection, float tick)
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();
        if (!player)
            return;

        if (slot < 9)
            slot += 9;

        GuiData &gui = mMinecraftGame->getGuiData();

        renderHoldProgress(slot, x, y, tick);
        highlight(slot, x, y);

        ItemInstance &item = player->getSupplies().getItem(slot, 0);

        auto drawIcon = [&](int px, int py) {
            if (item.isNull())
                return;

            int frame = item.mItem->mIsAnimated ? item.mItem->getAnimationFrameFor(player) : 0;
            ItemRenderer::getInstance().renderGuiItem((float)(px + 9), (float)(py + 7), item, frame, 0, 1.f, 1.f, 2.f);
        };

        int offset = 0;
        if (gui.mPickedSlot == slot)
        {
            if (!item.isNull() && item.mCount != gui.mPickedCount)
            {
                drawIcon(x, y);
                renderDurability(slot, x, y, false);
                renderCount(slot, x, y, item.mCount - gui.mPickedCount);
            }
            offset = AppPlatform::DAT_0x919FB4;
        }

        if (!item.isNull())
        {
            int px = x + offset, py = y + offset;
            drawIcon(px, py);
            renderDurability(slot, px, py, false);
            renderCount(slot, px, py, (gui.mPickedSlot == slot) ? gui.mPickedCount : item.mCount);
        }

        int selected = gui.mSelectedInventorySlot;
        if (selected < 9)
            selected += 9;

        if (slot == selected && drawSelection)
            m0x8->draw(Tessellator::instance, x + offset - 2, y + offset - 2);

        if (gui.mSelectedCreativeSlot == slot && drawSelection)
            m0x4->draw(Tessellator::instance, x - 2, y - 2);
    }
}    // namespace MC3DSPluginFramework