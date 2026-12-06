#pragma once

#include "BaseButton.hpp"

namespace MC3DSPluginFramework
{
    class BlankButton : public BaseButton
    {
        USE_GAME_ALLOCATOR
    public:
        // FUN_0x172944
        BlankButton(MinecraftGame *minecraftGame, int id, int x, int y, int w, int h) :
            BaseButton(minecraftGame, id, x, y, w, h, "", false) {}

        ~BlankButton() = default;

        void render(MinecraftGame *minecraftGame, int touchX, int touchY) override {};

    private:
        // 0x999938
    };
}    // namespace MC3DSPluginFramework