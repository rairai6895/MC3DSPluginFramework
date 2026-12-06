#pragma once

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\platform\\AppPlatform.cpp"
    class AppPlatform
    {
    public:
        static constexpr float DAT_0x919FAC         = 40.f;    // 0x919FAC
        static constexpr int   DAT_0x919FB4         = 8;    // 0x919FB4
        static constexpr float DAT_0x919FB8         = 256.f;    // 0x919FB8
        static constexpr float DAT_0x919FBC         = 256.f;    // 0x919FBC
        static constexpr int   TOP_SCREEN_WIDTH     = 400;    // 0x919FC4
        static constexpr int   TOP_SCREEN_HEIGHT    = 240;    // 0x919FC8
        static constexpr int   BOTTOM_SCREEN_WIDTH  = 320;    // 0x919FCC
        static constexpr int   BOTTOM_SCREEN_HEIGHT = 240;    // 0x919FD0

    public:
        static AppPlatform *singleton();
        void               *getUIScalingRules();

    private:
        // +0x4EC SystemKeyboard label
        // +0x4FA openSystemKeyboard
    };
}    // namespace MC3DSPluginFramework