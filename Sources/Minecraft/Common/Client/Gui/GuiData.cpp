#include "GuiData.hpp"
#include "Minecraft/Common/Client/Game/ClientInstance.hpp"
#include "Minecraft/Common/Client/Locale/Language.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"
#include "Minecraft/Common/Platform/AppPlatform.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x36BA3C
    MobEffectsOverlay::MobEffectsOverlay(ClientInstance *clientInstance) :
        mClientInstance(clientInstance),
        m0x14(clientInstance->getTextures(), ResourceLocation("textures/gui/gui", 0)) {}

    // FUN_0x1F20E8
    void TitleMessage::setTitle(const gstd::string &set)
    {
        m0x0 = set;
    }

    // FUN_0x62E0AC
    void GuiData::setTitle(const gstd::string &set)
    {
        mTitleMessage.setTitle(set);
        mClientInstance->onGameEventNotification(9);
    }

    // FUN_0x62DE68
    void GuiData::addMessage(gstd::string str, const gstd::vector<const char *> *params)
    {
        if (auto instance = SystemMessagesScreen::RunningInstance)
            instance->pushMessage(I18n::get(str, params), false);

        if (m0xD9)
            m0xF0 = 1.f;
    }

    // FUN_0x62D23C
    void GuiData::clearMessages()
    {
        mMessages.clear();
        m0x18 = 0;
    }

    // FUN_0x62D2C0
    bool GuiData::getTipMessage(gstd::string &out)
    {
        if (mTipMessage.empty())
            return false;

        out = std::move(mTipMessage);
        return true;
    }

    // FUN_0x62DBA0
    bool GuiData::getItemDescriptions(gstd::string &item, gstd::string &desc)
    {
        if (!m0x98)
            return false;

        if (m0x94 >= 2)
            return false;

        item  = mItemName;
        desc  = mDescriptions;
        m0x98 = 0;

        return true;
    }

    int GuiData::getNumSlots() const
    {
        return mNumSlots;
    }

    bool GuiData::handleClick()
    {
        if (m0x19 && m0x7C.isInside(m0x14, m0x16))
        {
            int relativeX = m0x14 - (AppPlatform::BOTTOM_SCREEN_WIDTH / 2 - mNumSlots * 17);
            int slot      = relativeX / 20;

            if (0 <= relativeX && slot >= 0 && slot < mNumSlots)
            {
                mClientInstance->getLocalPlayer()->getSupplies().selectSlot(slot, 0);
                return true;
            }
        }

        return false;
    }

    // FUN_0x62D788
    void GuiData::appendMessageEntry(const SystemMessagesScreen::Message &msg)
    {
        mMessages.push_back(msg);
    }

    // FUN_0x62D3FC
    void GuiData::queueAchievementToast(const gstd::string &unlocked)
    {
        mAchievementToastQueue.push_back(unlocked);
    }

    // FUN_0x62DBF0
    gstd::string GuiData::dequeAchievementToast()
    {
        gstd::string res = mAchievementToastQueue.front();
        mAchievementToastQueue.pop_front();
        return res;
    }

    bool GuiData::emptyAchievementToastQueue() const
    {
        return mAchievementToastQueue.empty();
    }

    // FUN_0x62DE28
    size_t GuiData::getAchievementToastQueueSize() const
    {
        return mAchievementToastQueue.size();
    }

    bool GuiData::FUN_0062d330() const
    {
        return 0.f < m0x100;
    }

    // FUN_0x72B8CC
    SelectedSlot GuiData::getHoldSlot()
    {
        return m0xE0;
    }

    // FUN_0x62D350
    int GuiData::itemCountItoa(char *out, int count)
    {
        if (count < 0)
            return 0;

        if (count <= 9)
        {
            out[0] = (char)count + '0';
            out[1] = 0;
            return 1;
        }

        if (count <= 99)
        {
            int tens = count / 10;
            int ones = count % 10;
            out[0]   = (char)tens + '0';
            out[1]   = (char)ones + '0';
            out[2]   = 0;
            return 2;
        }

        gstd::memcpy(out, "99+", 4);
        return 3;
    }

}    // namespace MC3DSPluginFramework