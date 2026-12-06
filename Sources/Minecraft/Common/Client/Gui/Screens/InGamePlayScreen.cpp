#include "InGamePlayScreen.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x31ED44
    // +0x8
    void InGamePlayScreen::_init(int width, int height)
    {
        reinterpret_cast<void (*)(InGamePlayScreen *, int, int)>(0x31ED44)(this, width, height);
    }

    // FUN_0x31D2C0
    // +0x1C
    void InGamePlayScreen::onFocusGained()
    {
        return;
    }

    gstd::string InGamePlayScreen::getName()
    {
        return "in_game_play_screen";
    }
}    // namespace MC3DSPluginFramework