#include "Hooks.hpp"
#include "Extensions/Event.hpp"
#include "Extensions/UserCode.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/GameMode/GameMode.hpp"
#include "Minecraft/Common/Client/Gui/Components/BaseButton.hpp"
#include "Minecraft/Common/Client/Gui/Screens/BaseScreen.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"
#include "Minecraft/Common/Thread.hpp"
#include "Minecraft/Common/World/Item/Crafting/Recipes.hpp"
#include "Minecraft/Common/World/Level/Chunk/LevelChunk.hpp"
#include "Minecraft/Common/World/Level/Dimension/Dimension.hpp"
#include <algorithm>

namespace MC3DSPluginFramework
{
    void Hooks::install()
    {
        constexpr u32 NOP = 0xE320F000;

        MainHook.initSubWrap(0x10001C, (u32)Main, 0);
        MainHook.enable();

        RegisterNbtTagsHook.initRoutine(0x7717BC, RegisterNbtTags);
        RegisterNbtTagsHook.enable();

        CreativeMenu_registerMenuItemsHook.initSubWrap(0x56C2AC, 0, (u32)CreativeMenu_registerMenuItems);
        CreativeMenu_registerMenuItemsHook.enable();

        // ボタンのバグ修正
        *(u32 *)0x9A144C = (u32)BaseButton_onTouchRelease;
        *(u32 *)0x9CB638 = (u32)BaseButton_onTouchRelease;
        *(u32 *)0x9D9F94 = (u32)BaseButton_onTouchRelease;
        *(u32 *)0x9DA454 = (u32)BaseButton_onTouchRelease;
        *(u32 *)0x9DAB9C = (u32)BaseButton_onTouchRelease;

        // 無駄なregisterCreativeItems呼び出しを削除
        *(u32 *)0x47AEEC = NOP;

        // 無駄なregisterRecipes呼び出しを削除
        *(u32 *)0x47AF04 = NOP;

        // SubChunkの無駄な__construct_array呼び出しを削除
        *(u32 *)0x661CF4 = NOP;

        Recipes_registerRecipesHook.initRoutine(0x635D08, Recipes_registerRecipes);
        Recipes_registerRecipesHook.enable();

        *(u32 *)0x1D5AB0 = 0xE3A03000;    // immediate false ブロック破壊時のラグ削除パッチ

        *(u32 *)0x99C39C = (u32)LocalPlayer_tick;
    }

    void Hooks::Main()
    {
        UserCode::onMainOnce();
    }

    // グローバル変数でstatic gstd::stringを初期化できないため、ゲームスレッドに初期化させる。
    // あらかじめ使うタグを登録しとく理由はNBTを扱う際に、gstd::stringのメモリ消費を最小限に抑えるため
    void Hooks::RegisterNbtTags(Regs &regs, u32 *sp, Asterium::AstHook *hook)
    {
        Tag::RepairCost          = "RepairCost",
        Tag::BlockEntityTag      = "BlockEntityTag",
        Tag::EntityId            = "EntityId",
        Tag::Delay               = "Delay",
        Tag::MinSpawnDelay       = "MinSpawnDelay",
        Tag::MaxSpawnDelay       = "MaxSpawnDelay",
        Tag::SpawnCount          = "SpawnCount",
        Tag::MaxNearbyEntities   = "MaxNearbyEntities",
        Tag::RequiredPlayerRange = "RequiredPlayerRange",
        Tag::SpawnRange          = "SpawnRange",
        Tag::CustomName          = "CustomName",
        Tag::Unbreakable         = "Unbreakable",
        Tag::customColor         = "customColor",
        Tag::ench                = "ench",
        Tag::id                  = "id",
        Tag::lvl                 = "lvl",
        Tag::display             = "display",
        Tag::Name                = "Name",
        Tag::Text1               = "Text1",
        Tag::Text2               = "Text2",
        Tag::Text3               = "Text3",
        Tag::Text4               = "Text4",
        Tag::Count               = "Count",
        Tag::Damage              = "Damage",
        Tag::Slot                = "Slot",
        Tag::Items               = "Items",
        Tag::Item                = "Item",
        Tag::tag                 = "tag",
        Tag::ItemRotation        = "ItemRotation";
        Tag::map_uuid            = "map_uuid";
        Tag::map_name_index      = "map_name_index";

        Event::States |= EventStates::RegisteredNbtTags;
    }

    bool Hooks::BaseButton_onTouchRelease(BaseButton *_this, MinecraftGame *minecraftGame, int touchX, int touchY)
    {
        bool clicked = _this->mDragging && _this->clicked(touchX, touchY);
        _this->released();

        if (!clicked)
            return false;

        if (_this->mButtonHandler)
            _this->mButtonHandler->_buttonClicked(*_this);

        return true;
    }

    void Hooks::CreativeMenu_registerMenuItems()
    {
        auto registerCreativeItem = reinterpret_cast<void (*)(const ItemInstance &)>(0x56E108);
        UserCode::registerCreativeItems(registerCreativeItem);
    }

    void Hooks::Recipes_registerRecipes(Regs &regs, u32 *sp, Asterium::AstHook *hook)
    {
        Recipes &_this = *reinterpret_cast<Recipes *>(regs.r0);
        _this.registerRecipes();
        UserCode::registerRecipes(_this);
    }

    void Hooks::LocalPlayer_tick(LocalPlayer *self)
    {
        reinterpret_cast<void (*)(LocalPlayer *)>(0x1931EC)(self);
        UserCode::onLocalPlayerTick(*self);
    }

}    // namespace MC3DSPluginFramework