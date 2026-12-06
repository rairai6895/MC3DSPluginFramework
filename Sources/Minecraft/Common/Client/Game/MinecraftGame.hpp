#pragma once

#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"
#include "Minecraft/Common/Client/Options/Options.hpp"
#include "Minecraft/Common/Platform/App.hpp"
#include "Minecraft/Common/Util/BoxedPtr.hpp"
#include "Minecraft/gstd/gstd_deque.hpp"
#include "Minecraft/src-deps/Renderer/MatrixStack.hpp"
#include "UserManager.hpp"

namespace MC3DSPluginFramework
{
    class ClientInstance;
    class Level;
    class Entity;
    class ScreenStack;
    class ScreenChooser;
    class Screen;
    class Dimension;
    class BlockPos;
    class BaseScreen;
    class Font;
    class ClientInputHandler;
    class ResourcePackManager;
    class ResourcePackRepository;
    class UserManager;
    class Options;
    class LocalPlayer;
    class GeometryGroup;
    class SkinRepository;
    class SkinGeometryGroup;
    class TextureGroup;
    class SoundEngine;
    class GameRenderer;
    class LevelRenderer;
    class GuiData;
    class MinecraftEventing;
    class Minecraft;

    namespace Social
    {
        class Multiplayer;
    }

    using ClientInstances = gstd::vector<gstd::unique_ptr<ClientInstance>>;

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\game\\MinecraftGame.cpp"
    class MinecraftGame : public App
    {
        USE_GAME_ALLOCATOR
    public:
        ~MinecraftGame() override;

        u32 offset(u32 offset = 0) const
        {
            return (u32)this + offset;
        }

        void                     onAppResumed();
        void                     _setupLevelRendering(Level *level, LocalPlayer *player);
        void                     pushScreen(BoxedPtr::Shared<Screen> newScreen);
        bool                     isShowingScreen(gstd::string screen) const;
        ScreenStack             &getScreenStack() const;
        ClientInstances         &getClientInstances();
        ClientInstance          &getClientInstance() const;
        LocalPlayer             *getPrimaryLocalPlayer();
        SkinRepository          &getSkinRepository() const;
        ResourcePackRepository  &getResourcePackRepository() const;
        ResourcePackManager     &getResourcePackManager() const;
        GeometryGroup           &getGeometryGroup() const;
        SkinGeometryGroup       &getSkinGeometryGroup() const;
        UserManager             &getUserManager() const;
        Social::Multiplayer     &getMultiPlayer() const;
        ScreenChooser           &getScreenChooser() const;
        Screen                  &getScreen() const;
        BoxedPtr::Shared<Screen> getScreenByName(const gstd::string &name) const;
        Font                    &getDefaultFont() const;
        Font                    &getSGAFont() const;
        Font                    &getSmallFont() const;
        ClientInputHandler      &getClientInputHandler() const;
        Options                 &getOptions() const;
        void                     schedulePopScreen(int popCount);
        TextureGroup            &getTextures() const;
        LevelRenderer           *getLevelRenderer() const;
        void                     playSound(u32 hashId, float volume, float pitch);
        GuiData                 &getGuiData() const;
        Minecraft               &getServerData() const;
        void                     onGameEventNotification(int p1);
        bool                     isShowingMenu() const;
        bool                     isGamePlayActive() const;
        SystemMessages          &getSystemMessages();

        bool onClientCreatedLevel(gstd::unique_ptr<Level> level, gstd::unique_ptr<LocalPlayer> player);

    private:
        // 0x9A6644

        u32                                      vtable2;    // +0x10 0x9A66E4
        u32                                      vtable3;    // +0x14 0x9A670C
        u32                                      m0x18;    // +0x18 0x736B6360
        u32                                      m0x1C;    // +0x1C 0
        u32                                      vtable4;    // +0x20 0x9A6744 LevelListener
        u32                                      vtable5;    // +0x24 0x9A67BC
        u32                                      m0x28;    // +0x28 0x400
        u32                                      m0x2C;    // +0x2C 0
        u32                                      m0x30;    // +0x30 0
        u32                                      m0x34;    // +0x34 0
        gstd::string                             m0x38;    // +0x38 serviceconfig.json
        u32                                      mWidth;    // +0x3C 0x190
        u32                                      mHeight;    // +0x40 0xF0
        u32                                      m0x44;    // +0x44 0
        gstd::unique_ptr<unknown_t<0x8>>         m0x48;    // +0x48 { vtable(0x9A4CFC), MinecraftGame* }
        gstd::unique_ptr<LevelRenderer>          mLevelRenderer;    // +0x4C
        gstd::unique_ptr<GameRenderer>           mGameRenderer;    // +0x50
        void                                    *m0x54;    // +0x54
        gstd::unique_ptr<TextureGroup>           mTextures;    // +0x58
        gstd::unique_ptr<Font>                   mDefaultFont;    // +0x5C
        gstd::unique_ptr<Font>                   mSGAFont;    // +0x60
        gstd::unique_ptr<Font>                   mSmallFont;    // +0x64
        void                                    *m0x68;    // +0x68 { vtable(0x9C4F24) }
        gstd::unique_ptr<ScreenStack>            mScreenStack;    // +0x6C
        u8                                       m0x70;    // +0x70 1
        gstd::unique_ptr<unknown_t<0x7C>>        m0x74;    // +0x74
        gstd::unique_ptr<unknown_t<0x14>>        m0x78;    // +0x78
        void                                    *m0x7C;    // +0x7C
        u8                                       m0x80;    // +0x80  0
        unknown_map_t                            m0x84;    // 空
        unknown_map_t                            m0xA0;    // 空
        gstd::unique_ptr<unknown_t<>>            m0xBC;    // +0xBC
        ClientInstances                          mClientInstances;    // +0xC0
        u32                                      m0xCC;    // +0xCC
        gstd::unique_ptr<ClientInputHandler>     mClientInputHandler;    // +0xD0
        gstd::unique_ptr<GuiData>                mGuiData;    // +0xD4
        void                                    *m0xD8;    // +0xD8
        gstd::unique_ptr<SoundEngine>            mSoundEngine;    // +0xDC
        void                                    *m0xE0;    // +0xE0
        gstd::unique_ptr<unknown_t<0x40>>        mMobEffectsLayout;    // +0xE4
        gstd::unique_ptr<unknown_t<0x30>>        m0xE8;    // +0xE8
        u32                                      m0xEC;    // +0xEC 0
        u32                                      m0xF0;    // +0xF0 0
        gstd::unique_ptr<SkinRepository>         mSkinRepository;    // +0xF4
        void                                    *m0xF8;    // +0xF8
        u32                                      m0xFC;    // +0xFC 0
        gstd::unique_ptr<ResourcePackRepository> mResourcePackRepository;    // +0x100
        gstd::unique_ptr<ResourcePackManager>    mResourcePackManager;    // +0x104
        void                                    *m0x108;    // +0x108
        gstd::unique_ptr<GeometryGroup>          mGeometryGroup;    // +0x10C
        gstd::unique_ptr<SkinGeometryGroup>      mSkinGeometryGroup;    // +0x110
        gstd::unique_ptr<UserManager>            mUserManager;    // +0x114
        gstd::unique_ptr<Social::Multiplayer>    mMultiplayer;    // +0x118
        void                                    *m0x11C;    // +0x11C { vtable(0x9DAE54), void* }
        void                                    *m0x120;    // +0x120 { vtable(0x9DAE68), void*}
        u32                                      m0x124;    // +0x124 0
        u32                                      m0x128;    // +0x128 0
        u32                                      m0x12C;    // +0x12C 0
        u32                                      m0x130;    // +0x130 0
        u32                                      m0x134;    // +0x134 0
        BoxedPtr::Shared<unknown_t<>>            m0x138;    // +0x138
        BoxedPtr::Shared<unknown_t<>>            m0x140;    // +0x140
        gstd::unique_ptr<ScreenChooser>          mScreenChooser;    // +0x148
        gstd::unique_ptr<unknown_t<>>            m0x14C;    // +0x14C 0
        u32                                      m0x150;    // +0x150 0
        gstd::unique_ptr<unknown_t<>>            m0x154;    // +0x154
        u32                                      m0x158;    // +0x158 0
        u8                                       m0x15C;    // +0x15C
        void                                    *m0x160;    // +0x160 { float(2.75), float(0.3636) }
        u32                                      m0x164;    // +0x164 0x72757478
        u32                                      m0x168;    // +0x168 0
        u32                                      m0x16C;    // +0x16C 0
        u32                                      m0x170;    // +0x170 0
        u32                                      m0x174;    // +0x174 0
        u32                                      m0x178;    // +0x178 0x0A007400
        u32                                      m0x17C;    // +0x17C 0
        gstd::string                             m0x180;    // +0x180
        gstd::string                             m0x184;    // +0x184
        u32                                      m0x188;    // +0x188 0x61000000
        u32                                      m0x18C;    // +0x18C 0xFFFFFFFF
        u32                                      m0x190;    // +0x190 0xFFFFFFFF
        u8                                       m0x194;    // +0x194
        gstd::string                             m0x198;    // +0x198
        u16                                      m0x19C;    // +0x19C
        gstd::unique_ptr<MinecraftEventing>      mMinecraftEventing;    // +0x1A0
        int                                      m0x1A4;
        gstd::unique_ptr<unknown_t<>>            m0x1A8;
        gstd::unique_ptr<unknown_t<>>            m0x1AC;
        int                                      m0x1B0;
        gstd::string                             m0x1B4;
        int                                      m0x1B8;
        int                                      m0x1BC;
        char                                     m0x1C0;
        bool                                     m0x1C1;
        gstd::deque<int>                         m0x1C4;
        gstd::string                             m0x1F0;
        int                                      m0x1F4;
        unknown_vector_t                         m0x1F8;
        unknown_vector_t                         m0x204;
        int                                      m0x210;
        int                                      m0x214;
        unknown_map_t                            m0x218;
        unknown_map_t                            m0x234;
        char                                     m0x250;
        char                                     m0x251;
        char                                     m0x252;

    public:
        char m0x253;    // inServer?

    private:
        int                           m0x254;
        SystemMessages                mSystemMessages;    // +0x258
        char                          m0x36C;
        gstd::unique_ptr<unknown_t<>> m0x370;
        char                          m0x374;
        int                           m0x378;
        int                           m0x37C;
        char                          m0x380;
        int                           m0x384;
        char                          m0x388;
        int                           m0x38C;
        int                           m0x390;
        char                          m0x394;
        int                           m0x398;
        char                          m0x39C;
        MaterialPtr                   m0x3A0;
        MaterialPtr                   m0x3AC;
        int                           m0x3B8;
        int                           m0x3BC;
        int                           m0x3C0;
        char                          m0x3C4;
        char                          m0x3C5;
        char                          m0x3C6;
        bool                          mOpenManual;    // +0x3C7
        char                          m0x3C8;
        int                           m0x3CC;
        int                           m0x3D0;
        int                           m0x3D4;
        char                          m0x3D8;
        float                         m0x3DC;
        float                         m0x3E0;
        int                           m0x3E4;
        int                           m0x3E8;
        int                           m0x3EC;
        int                           m0x3F0;
        int                           m0x3F4;
        MatrixStack::Ref              m0x3F8;
        MatrixStack::Ref              m0x400;
        int                           m0x408;
        gstd::string                  m0x40C;
        char                          m0x410;
        int                           m0x414;
    };
}    // namespace MC3DSPluginFramework