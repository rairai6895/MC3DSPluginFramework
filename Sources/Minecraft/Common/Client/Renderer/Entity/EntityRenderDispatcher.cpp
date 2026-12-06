#include "EntityRenderDispatcher.hpp"
#include "Minecraft/Common/Logger.hpp"

namespace MC3DSPluginFramework
{
    void EntityRenderDispatcher::createInstance(MinecraftGame *minecraftGame, ClientInstance *clientInstance)
    {
        reinterpret_cast<void (*)(MinecraftGame *, ClientInstance *)>(0x444E14)(minecraftGame, clientInstance);
    }

    // FUN_0x44907C
    bool EntityRenderDispatcher::hasInstance()
    {
        return (bool)mInstance;
    }

    // FUN_0x444CA0
    EntityRenderDispatcher *EntityRenderDispatcher::getInstance()
    {
        return mInstance.get();
    }

    // FUN_0x444CB0
    void *EntityRenderDispatcher::getRenderer(int rendererId) const
    {
        ASSERT(rendererId >= 0 && rendererId < _ER_RENDERERS_COUNT, "Invalid mRenderer requested");

        return mRenderer[rendererId];
    }

    MinecraftGame &EntityRenderDispatcher::getMinecraftGame() const
    {
        return *mMinecraftGame;
    }

    ClientInstance &EntityRenderDispatcher::getClientInstance() const
    {
        return *mClientInstance;
    }

    Font *EntityRenderDispatcher::getFont() const
    {
        return mFont;
    }

}    // namespace MC3DSPluginFramework