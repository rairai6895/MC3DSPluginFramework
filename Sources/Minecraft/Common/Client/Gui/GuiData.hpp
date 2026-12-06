#pragma once

#include "GuiComponent.hpp"
#include "Minecraft/Common/Platform/AppPlatformListener.hpp"
#include "Minecraft/Common/World/Inventory/Container.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/gstd/gstd_deque.hpp"
#include "Minecraft/src-deps/Input/RectangleArea.hpp"
#include "Screens/SystemMessagesScreen.hpp"

namespace MC3DSPluginFramework
{
    class ClientInstance;

    class MobEffectsOverlay
    {
        USE_GAME_ALLOCATOR
    public:
        MobEffectsOverlay(ClientInstance *clientInstance);
        virtual ~MobEffectsOverlay();

    private:
        // 0x9B7AB4

        ClientInstance               *mClientInstance;    // +0x4
        gstd::vector<unknown_t<0x24>> m0x8;
        TexturePtr                    m0x14;
    };

    class TitleMessage
    {
        USE_GAME_ALLOCATOR
    public:
        void setTitle(const gstd::string &set);

    private:
        gstd::string m0x0;
        gstd::string m0x4;
        int          m0x8;
        int          m0xC;
        int          m0x10;
        gstd::string m0x14;
        gstd::string m0x18;
    };

    class GuiData : public GuiComponent, public AppPlatformListener
    {
        USE_GAME_ALLOCATOR
    public:
        void setSelectedInventorySlot(int set)
        {
            mSelectedInventorySlot = set;
        }

        TexturePtr &getIcons()
        {
            return m0x2D4;
        }

    public:
        void setTitle(const gstd::string &set);
        void addMessage(gstd::string str, const gstd::vector<const char *> *params);
        void clearMessages();
        bool getTipMessage(gstd::string &out);
        bool getItemDescriptions(gstd::string &item, gstd::string &desc);

        int  getNumSlots() const;
        bool handleClick();
        void appendMessageEntry(const SystemMessagesScreen::Message &msg);

        void         queueAchievementToast(const gstd::string &unlocked);
        gstd::string dequeAchievementToast();
        bool         emptyAchievementToastQueue() const;
        size_t       getAchievementToastQueueSize() const;

        bool         FUN_0062d330() const;
        SelectedSlot getHoldSlot();

        static int itemCountItoa(char *out, int count);

    private:
        // 0x9CE2F8
        // 0x9CE310

        ClientInstance *mClientInstance;    // +0xC
        int             m0x10;
        u16             m0x14;
        u16             m0x16;
        u8              m0x18;

    public:
        u8 m0x19;

    private:
        int m0x1C;
        u8  m0x20;
        int mNumSlots;    // +0x24

    public:
        int m0x28;

    private:
        int m0x2C;

    public:
        double m0x30;

    private:
        MobEffectsOverlay                           mMobEffectsOverlay;
        RectangleArea                               m0x6C;
        RectangleArea                               m0x7C;
        gstd::string                                mItemName;    // +0x8C
        gstd::string                                mDescriptions;    // +0x90
        float                                       m0x94;
        u8                                          m0x98;
        gstd::vector<SystemMessagesScreen::Message> mMessages;    // +0x9C
        gstd::vector<gstd::string>                  m0xA8;
        int                                         m0xB4;
        TitleMessage                                mTitleMessage;    // +0xB8
        int                                         m0xD4;
        u8                                          m0xD8;
        u8                                          m0xD9;
        u8                                          m0xDA;
        u8                                          m0xDB;

    public:
        float m0xDC;

    private:
        SelectedSlot m0xE0;    // 多分holdSlot？
        u8           m0xE8;
        int          m0xEC;
        float        m0xF0;
        float        m0xF4;
        int          m0xF8;
        gstd::string mTipMessage;
        float        m0x100;
        float        m0x104;
        int          m0x108;

    public:
        int mPickedSlot;    // +0x10C
        int mSelectedInventorySlot;    // +0x110
        int mSelectedCreativeSlot;    // +0x114

    public:
        int mPickedCount;    // +0x118

    private:
        int         m0x11C;
        Mesh        m0x120;
        Mesh        m0x184;
        Mesh        m0x1E8;
        Mesh        m0x24C;
        MaterialPtr m0x2B0;
        MaterialPtr m0x2BC;
        MaterialPtr m0x2C8;
        TexturePtr  m0x2D4;    // textures/gui/icons
        TexturePtr  m0x2F4;

    public:
        TexturePtr m0x314;    // textures/gui/gui

    private:
        gstd::deque<gstd::string> mAchievementToastQueue;
    };
}    // namespace MC3DSPluginFramework