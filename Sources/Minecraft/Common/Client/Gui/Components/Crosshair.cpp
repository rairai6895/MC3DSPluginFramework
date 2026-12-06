#include "Crosshair.hpp"
#include "../../Game/MinecraftGame.hpp"
#include "../../Renderer/Renderer/ShaderColor.hpp"
#include "../GuiData.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x673E78
    Crosshair::Crosshair(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(minecraftGame, x, y), mMat(reinterpret_cast<RenderMaterialGroup *>(0xAC41E8), "ui_crosshair") {}

    // FUN_0x673D88
    void Crosshair::render(float tick)
    {
        if (!mMinecraftGame->getPrimaryLocalPlayer())
            return;

        Options &options = mMinecraftGame->getOptions();

        if (options.getByte(Options::hidegui))
            return;

        if (options.getInt(Options::thirdperson) != 0)
            return;

        ShaderColor::currentShaderColor.setColor(Color(0.75f, 0.75f, 0.75f, 1.f));
        blit(mMinecraftGame->getGuiData().getIcons(), mX - 8, mY - 8, 0, 0, 16, 16, 0, 0, &mMat);
        ShaderColor::currentShaderColor.setColor(Color::WHITE);
    }

}    // namespace MC3DSPluginFramework