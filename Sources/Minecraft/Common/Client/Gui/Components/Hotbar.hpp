#pragma once

#include "../HudComponent.hpp"
#include "ItemPane.hpp"
#include "NinePatch.hpp"

namespace MC3DSPluginFramework
{
    class Hotbar : public HudComponent, public ItemPane
    {
        USE_GAME_ALLOCATOR
    public:
        Hotbar(MinecraftGame *minecraftGame, int x, int y);
        ~Hotbar() override = default;    // FUN_0x674CF0

        void render(float tick) override;

        bool handlePointerPressed(bool isPressed);

        void FUN_00674834();

    private:
        // 0x9D46C8
        // 0x9D46E8

        gstd::unique_ptr<NinePatchLayer> m0x30;
        Mesh                             m0x34;
        TexturePtr                       m0x98;
        int                              m0xB8;
        int                              m0xBC;
    };
}    // namespace MC3DSPluginFramework