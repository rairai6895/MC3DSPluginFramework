#include "LocalPlayer.hpp"
#include "../Gui/GuiData.hpp"
#include "Minecraft/Common/Client/Gui/Screens/ScreenChooser.hpp"

namespace MC3DSPluginFramework
{
    void LocalPlayer::pickBlockCreative(HitResult &hitResult, bool saveBlockEntityNbt)
    {
        reinterpret_cast<void (*)(LocalPlayer *, HitResult &, bool)>(0x196AF4)(this, hitResult, saveBlockEntityNbt);
    }

    void LocalPlayer::addItemCreative(const ItemInstance &item)
    {
        reinterpret_cast<void (*)(LocalPlayer *, const ItemInstance &)>(0x19562C)(this, item);
    }

    // FUN_0x6A6910
    ClientInstance &LocalPlayer::getClient()
    {
        return *mClientInstance;
    }

    // FUN_0x72717C
    float LocalPlayer::getExperience()
    {
        return getAttributeInstance(Attribute::XP).getCurrentValue();
    }

    // FUN_0x194C34
    // +0x4C4
    void LocalPlayer::openContainer(const BlockPos &pos)
    {
        if (canOpenContainer())
        {
            mClientInstance->getScreenChooser().pushContanerScreen(pos, 0, true);
        }
    }

    // FUN_0x194BDC
    // +0x51C
    void LocalPlayer::openInventory()
    {
        mClientInstance->getScreenChooser().pushContanerInventoryScreen(isCreative(), BlockPos(), 0);
    }

    // FUN_0x62DE38
    // +0x52C
    void LocalPlayer::pushMessage(gstd::string str, const gstd::vector<const char *> *params)
    {
        mClientInstance->getGuiData().addMessage(str, params);
    }

}    // namespace MC3DSPluginFramework