#pragma once

namespace MC3DSPluginFramework
{
    class Recipes;
    class ItemInstance;
    class LocalPlayer;

    namespace UserCode
    {
        void onMainOnce();
        void registerRecipes(Recipes &recipes);
        void registerCreativeItems(void (*registerCreativeItem)(const ItemInstance &));
        void onLocalPlayerTick(LocalPlayer &self);
    }    // namespace UserCode
}    // namespace MC3DSPluginFramework