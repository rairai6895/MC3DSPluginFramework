#pragma once

#include "Minecraft/Common/Client/Gui/Screens/Screen.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/src-deps/3DS/nn/os/os_CriticalSection.hpp"

namespace MC3DSPluginFramework
{
    class MinecraftGame;
    class ClientInstance;

    class SystemMessages
    {
        USE_GAME_ALLOCATOR
    public:
        bool FUN_006d1d54()
        {
            return m0x112 ? 0 : m0x110;
        }

        void FUN_002be0a0()
        {
            m0x110 = 0;
        }

        bool FUN_006d1d6c()
        {
            return m0x112 ? 0 : m0x111;
        }

        void FUN_002be10c()
        {
            m0x111 = 0;
        }

        float        m0x0;
        int          m0x4;
        gstd::string m0x8;
        char         m0xC[256];
        int          m0x10C;
        char         m0x110;
        char         m0x111;
        char         m0x112;
    };

    class SystemMessagesScreen : public Screen
    {
        USE_GAME_ALLOCATOR
    public:
        static inline SystemMessagesScreen *&RunningInstance = *(SystemMessagesScreen **)0xA31AD8;

        struct Message
        {
            u32          mCurrentTick = 0;    // +0x0
            u32          mMaxTick     = 200;    // +0x4
            gstd::string mRaw;    // +0x8
            gstd::string mName;    // +0xC
            gstd::string mFormatted;    // +0x10
            u8           m0x14;    // +0x14
            u8           m0x15;    // +0x15

            // FUN_0x119088
            Message(const gstd::string &name, const gstd::string &msg, int maxTick, u8 p4) :
                mCurrentTick(0),
                mMaxTick(maxTick),
                mRaw(msg),
                mName(name),
                m0x14(p4),
                m0x15(0)
            {
                if (name.empty())
                    mFormatted = msg;
                else
                {
                    gstd::string s("<");
                    s += name;
                    s += "> ";
                    s += msg;
                    mFormatted = s;
                }
            }

            // FUN_0x1527CC
            void tick()
            {
                ++mCurrentTick;
            }

            // FUN_0x6950F0
            bool isTimeUp()
            {
                return mMaxTick < mCurrentTick;
            }
        };

    public:
        SystemMessagesScreen(MinecraftGame *minecraftGame, ClientInstance *clientInstance);
        ~SystemMessagesScreen() override = default;

        void         tick() override;
        bool         renderGameBehind() override;
        bool         absorbsInput() override;
        bool         isModal() override;
        bool         isShowingMenu() const override;
        bool         renderOnlyWhenTopMost() override;
        gstd::string getName() override;
        void         render(int touchX, int touchY, int useScreen, float tick) override;
        void         setupComponents() override;

        void renderMessages(int touchX, int touchY, int useScreen, float tick);
        void pushMessage(const gstd::string &msg, bool isKey);

    private:
        // 0x9BF7B0

    protected:
        nn::os::CriticalSection mMutex;
        gstd::vector<Message>   mMessages;
    };
}    // namespace MC3DSPluginFramework