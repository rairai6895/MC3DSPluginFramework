#pragma once

#include "NinePatch.hpp"

namespace MC3DSPluginFramework
{
    class ItemInstance;

    class ItemPane
    {
        USE_GAME_ALLOCATOR
    public:
        ItemPane(MinecraftGame *minecraftGame);
        virtual ~ItemPane() = default;    // FUN_0x1EDA64

        void render(int slot, int x, int y, bool drawSelection, float tick);
        void renderCooldown(float scale, int slot, int x, int y);
        void renderHoldProgress(int slot, int x, int y, float tick);
        void highlight(int slot, int x, int y);
        void renderDurability(int slot, int x, int y, bool inBatch);
        void renderCountText(const ItemInstance &item, int x, int y, int count);
        void renderCount(int slot, int x, int y, int count);

    private:
        // 0x9A2818

        gstd::unique_ptr<NinePatchLayer> m0x4;
        gstd::unique_ptr<NinePatchLayer> m0x8;
        MinecraftGame                   *mMinecraftGame;
    };
}    // namespace MC3DSPluginFramework