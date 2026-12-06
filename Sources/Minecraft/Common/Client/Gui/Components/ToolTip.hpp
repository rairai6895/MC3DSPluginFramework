#pragma once

#include "../HudComponent.hpp"
#include "Minecraft/gstd/gstd_deque.hpp"

namespace MC3DSPluginFramework
{
    class NinePatchLayer;

    class ToolTip : public HudComponent
    {
        USE_GAME_ALLOCATOR
    public:
        ToolTip(MinecraftGame *minecraftGame, int x, int y, int textX, int textY, const gstd::string &p6);
        ~ToolTip() override = default;

        void render(float tick) override;

        void setCoordinate(const gstd::string &str);
        void updateText(const gstd::string &str);
        void addLine(const gstd::string &line);

    private:
        void FUN_0033eb5c();

    private:
        // 0x9B5358

        int                              mTextX;    // +0x20
        int                              mTextY;    // +0x24
        gstd::unique_ptr<NinePatchLayer> m0x28;    // +0x28
        gstd::unique_ptr<NinePatchLayer> m0x2C;    // +0x2C
        gstd::deque<gstd::string>        m0x30;    // +0x30
        gstd::string                     mTipText;    // +0x5C
        u8                               m0x60;    // +0x60
        int                              m0x64;    // +0x64
        int                              m0x68;    // +0x68
        u8                               m0x6C;    // +0x6C
        gstd::string                     m0x70;    // +0x70
        u8                               m0x74;    // +0x74
    };
}    // namespace MC3DSPluginFramework