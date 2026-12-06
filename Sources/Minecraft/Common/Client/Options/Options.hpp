#pragma once

#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    class MinecraftOptionValue;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\options\\Options.cpp"
    class Options
    {
        USE_GAME_ALLOCATOR
    public:
        enum class Type {
            Byte,
            Float,
            String,
            Int,
        };

        using Option = std::pair<Type, gstd::string>;

        static inline const Option
            &music                           = *(Option *)0xA31C4C,
            &sound                           = *(Option *)0xA31C54,
            &invertYAxis                     = *(Option *)0xA31C5C,
            &sensitivity                     = *(Option *)0xA31C64,
            &renderDistance                  = *(Option *)0xA31C6C,
            &particleRenderDistance          = *(Option *)0xA31C74,
            &viewBobbing                     = *(Option *)0xA31C7C,
            &limitFramerate                  = *(Option *)0xA31C84,
            &difficulty                      = *(Option *)0xA31C8C,
            &graphics                        = *(Option *)0xA31C94,
            &transparentleaves               = *(Option *)0xA31C9C,
            &uiprofile                       = *(Option *)0xA31CA4,
            &guiScale_optionName             = *(Option *)0xA31CAC,
            &dev_use_fps_independent_turning = *(Option *)0xA31CB4,
            &filelocation_title              = *(Option *)0xA31CBC,
            &thirdperson                     = *(Option *)0xA31CC4,
            &hidegui                         = *(Option *)0xA31CCC,
            &multiplayergame                 = *(Option *)0xA31CD4,
            &servervisible                   = *(Option *)0xA31CDC,
            &xboxlivevisible                 = *(Option *)0xA31CE4,
            &lefthanded                      = *(Option *)0xA31CEC,
            &usetouchscreen                  = *(Option *)0xA31CF4,
            &usetouchpad                     = *(Option *)0xA31CFC,
            &swapJumpAndSneak                = *(Option *)0xA31D04,
            &destroyvibration                = *(Option *)0xA31D0C,
            &autojump                        = *(Option *)0xA31D14,
            &toggleCrouch                    = *(Option *)0xA31D1C,
            &resourcepacks                   = *(Option *)0xA31D24,
            &fancyskies                      = *(Option *)0xA31D2C,
            &buttonSize                      = *(Option *)0xA31D34,
            &name                            = *(Option *)0xA31D3C,
            &skin                            = *(Option *)0xA31D44,
            &worldsizelimit                  = *(Option *)0xA31D4C,
            &gamma                           = *(Option *)0xA31D54,
            &dev_createRealmWithoutPurchase  = *(Option *)0xA31D5C,
            &dev_offersUnlocked              = *(Option *)0xA31D64,
            &dev_storeOfferQueryRequiresXbl  = *(Option *)0xA31D6C,
            &dev_renderBoundingBox           = *(Option *)0xA31D74,
            &dev_renderPaths                 = *(Option *)0xA31D7C,
            &dev_renderGoalState             = *(Option *)0xA31D84,
            &dev_resetClientId               = *(Option *)0xA31D8C,
            &fullscreen                      = *(Option *)0xA31D94,
            &fov                             = *(Option *)0xA31D9C,
            &msaa                            = *(Option *)0xA31DA4,
            &texelAA                         = *(Option *)0xA31DAC,
            &maxFramerate                    = *(Option *)0xA31DB4,
            &dev_enableDebugHudOverlay       = *(Option *)0xA31DBC,
            &dev_showBuildInfo               = *(Option *)0xA31DC4,
            &showAdvancedVideoSettings       = *(Option *)0xA31DCC,
            &dev_showChunkMap                = *(Option *)0xA31DD4,
            &dev_enableProfiler              = *(Option *)0xA31DDC,
            &dev_achievementsAlwaysEnabled   = *(Option *)0xA31DE4,
            &dev_useLocalServer              = *(Option *)0xA31DEC,
            &dev_useIPv6Only                 = *(Option *)0xA31DF4,
            &dev_connectionQuality           = *(Option *)0xA31DFC,
            &dev_useRetailXboxSandbox        = *(Option *)0xA31E04,
            &dev_realmsEnvironment           = *(Option *)0xA31E0C,
            &dev_realmsEndpoint              = *(Option *)0xA31E14,
            &dev_realmsEndpointPayment       = *(Option *)0xA31E1C,
            &dev_realmsRelyingParty          = *(Option *)0xA31E24,
            &dev_realmsRelyingPartyPayment   = *(Option *)0xA31E2C;

        Options(gstd::string unknown1 /* "extdata:/" */, u8 unknown2, gstd::unique_ptr<MinecraftOptionValue> &&unknown3, u32 unknown4);
        void  setFloat(const Option &option, float value);
        float getFloat(const Option &option);
        void  setByte(const Option &option, u8 value);
        u8    getByte(const Option &option);
        void  setInt(const Option &option, int value);
        int   getInt(const Option &option);

        gstd::string getUsername();

    private:
        gstd::string         mFile;    // +0 options.txt
        int                  m0x4;    // +0x4
        int                  m0x8;    // +0x8
        int                  m0xC;    // +0xC
        gstd::vector<void *> mOptionObserversBool;    // +0x10
        gstd::vector<void *> mOptionObserversFloat;    // +0x1C
        gstd::vector<void *> mOptionObserversInt;    // +0x28
        gstd::vector<void *> mOptionObserversString;    // +0x34
        gstd::vector<void *> mOptionLocks;    // +0x40
        u8                   m0x4C;    // +0x4C
        float                mMusic;    // +0x50
        float                mSound;    // +0x54
        float                mSensitivity1;    // +0x58
        float                mSensitivity2;    // +0x5C
        bool                 mInvertYAxis;    // +0x60
        int                  mRenderDistance;    // +0x64
        int                  m0x68;    // +0x68
        bool                 mViewBobbing;    // +0x6C
        bool                 mLimitFramerate;    // +0x6D
        bool                 mGraphics;    // +0x6E
        bool                 mTransparentleaves;    // +0x6F
        bool                 m0x70;    // +0x70
        bool                 m0x71;    // +0x71
        bool                 m0x72;    // +0x72
        bool                 m0x73;    // +0x73
        bool                 mAutojump;    // +0x74
        bool                 m0x75;    // +0x75
        bool                 m0x76;    // +0x76
        char                 m0x77;    // +0x77
        void                *m0x78;    // +0x78
        void                *m0x7C;    // +0x7C
        void                *m0x80;    // +0x80
        void                *m0x84;    // +0x84
        int                  m0x88;    // +0x88
        void                *m0x8C;    // +0x8C
        void                *m0x90;    // +0x90
        gstd::string         mLanguageLocale;    // +0x94
        int                  m0x98;    // +0x98
        int                  m0x9C;    // +0x9C
        bool                 mHidegui;    // +0xA0
        int                  m0xA4;    // +0xA4
        int                  mPersonPerspective;    // +0xA8
        int                  m0xAC;    // +0xAC
        int                  m0xB0;
        int                  m0xB4;
        int                  m0xB8;
        int                  m0xBC;
        int                  m0xC0;
        int                  m0xC4;
        int                  m0xC8;
        int                  m0xCC;
        int                  m0xD0;
        int                  m0xD4;
        int                  m0xD8;
        int                  m0xDC;
        int                  m0xE0;
        int                  m0xE4;
        int                  m0xE8;
        int                  m0xEC;
        int                  m0xF0;
        int                  m0xF4;
        int                  m0xF8;
        int                  m0xFC;
        int                  m0x100;
        bool                 m0x104;
        bool                 m0x105;
        bool                 m0x106;
        bool                 m0x107;
        float                m0x108;
        int                  m0x10C;
        int                  m0x110;
        float                m0x114;
        float                m0x118;
        int                  m0x11C;    // bools or int
        int                  m0x120;
        int                  m0x124;    // bools
        float                m0x128;
        float                m0x12C;
        int                  m0x130;
        gstd::string         mUsername;    // +0x134
        gstd::string         mSkin;    // +0x138
        gstd::string         m0x13C;
        gstd::string         m0x140;
        gstd::string        *m0x144;
        int                  m0x148;
        int                  m0x14C;
        int                  m0x150;
        bool                 m0x154;
        int                  m0x158;    // int? 1
        int                  m0x15C;    // int? 1
        int                  m0x160;    // int? 7
        int                  m0x164;    // int? 1
        float                m0x168;
        u32                  m0x16C;
        float                m0x170;
        int                  m0x174;    // bools
        int                  m0x178;    // bools
        int                  m0x17C;
        int                  m0x180;
        int                  m0x184;    // bools?
        int                  m0x188;    // -1
        int                  m0x18C;    // -1
        int                  m0x190;
        int                  m0x194;
        int                  m0x198;    // 1
        int                  m0x19C;    // 2
        gstd::string         mLink1;    // +0x1A0 http://127.0.0.1:8080/
        gstd::string         mLink2;    // +0x1A4  http://127.0.0.1:8085/
        gstd::string         mLink3;    // +0x1A8  http://pocket-dev.realms.minecraft.net/
        gstd::string         mLink4;    // +0x1AC  http://payments-dev.realms.minecraft.net/
        int                  m0x1B0;    // 3
        int                  m0x1B4;
        int                  m0x1B8;
        int                  m0x1BC;
        int                  m0x1C0;
        int                  m0x1C4;
        int                  m0x1C8;
        int                  m0x1CC;
        int                  m0x1D0;
        int                  m0x1D4;
        int                  m0x1D8;
        int                  m0x1DC;
        int                  m0x1E0;

    public:
        int m0x1E4;

    private:
        int m0x1E8;
        int m0x1EC;
        int m0x1F0;
        // ...
    };
}    // namespace MC3DSPluginFramework