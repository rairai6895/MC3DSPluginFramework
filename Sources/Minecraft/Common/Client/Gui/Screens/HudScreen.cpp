#include "HudScreen.hpp"
#include "../../Game/ClientInstance.hpp"
#include "../../Game/MinecraftGame.hpp"
#include "../../Player/LocalPlayer.hpp"
#include "../GuiData.hpp"
#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"
#include "Minecraft/Common/Client/Renderer/Renderer/ShaderColor.hpp"
#include "Minecraft/Common/Platform/AppPlatform.hpp"
#include "Minecraft/Common/Platform/Platform.hpp"
#include "Minecraft/Common/World/Effect/MobEffect.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"
#include "Minecraft/Common/World/Level/SavedData/MapItemSavedData.hpp"
#include "Minecraft/Other/TextCode.hpp"
#include "Minecraft/src-deps/Renderer/TextureGroup.hpp"
#include "ScreenChooser.hpp"
#include <memory>

namespace MC3DSPluginFramework
{
    // FUN_0x6791D8
    HudScreen::HudScreen(MinecraftGame *minecraftGame, ClientInstance *clientInstance) :
        Screen(minecraftGame, clientInstance),
        m0x1C0((RenderMaterialGroup *)0xAC4250, "entity_map"),
        m0x1CC(mMinecraftGame->getTextures(), ResourceLocation("textures/map/map_icons", 0)),
        m0x1EC(0),
        m0x1F0(-1),
        m0x1F4(1),
        mPrevPos(0, 999, 0),
        m0x20C(0),
        m0x20D(0)
    {
    }

    // FUN_0x679340
    HudScreen::~HudScreen()
    {
        for (auto &m : m0x230)
        {
            mMinecraftGame->getTextures().unloadTexture(ResourceLocation(("map/" + m).c_str(), 1));
        }

        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();
        if (player)
        {
            Level &level = player->getLevel();

            if (level.isClientSide())
                level.deleteMapData();
        }
    }

    // FUN_0x678BD8
    // +0x38
    void HudScreen::tick()
    {
        mHealthGage->tick();
        mArmorGage->tick();
        mHungerGage->tick();
        mOxygenGage->tick();
        mBossHealthBar->tick();
        mExperienceBar->tick();
        mRideEntityHealth->tick();
        mAchievementToast->tick();

        LocalPlayer *p = mMinecraftGame->getPrimaryLocalPlayer();

        if (p)
        {
            Vec3<float> &plPos = p->getPos();
            BlockPos     nPos(plPos.x, plPos.y, plPos.z);

            if (mPrevPos != nPos)
            {
                mPrevPos = nPos;
                mToolTip->setCoordinate(Util::format("X: %d, Y: %d, Z: %d", nPos.x, nPos.y, nPos.z));
            }
        }
        else
        {
            mPrevPos = {};
        }

        GuiData     &guiData = mMinecraftGame->getGuiData();
        u8           iVar8   = guiData.FUN_0062d330();
        gstd::string tipMessage;

        if ((iVar8 /*new?*/ && !m0x20C /*prev?*/) && (guiData.getTipMessage(tipMessage), !tipMessage.empty()))
        {
            mToolTip->updateText(tipMessage);
        }

        m0x20C = iVar8;

        updateItemToolTip();

        if (Level *level = mMinecraftGame->getServerData().getLevel())
        {
            if (!level->isClientSide())
            {
                SystemMessages &sm = mMinecraftGame->getSystemMessages();

                if (sm.FUN_006d1d54())
                {
                    if (auto scr = SystemMessagesScreen::RunningInstance)
                        scr->pushMessage(sm.m0xC, false);

                    sm.FUN_002be0a0();
                }
                if (sm.FUN_006d1d6c())
                {
                    mMinecraftGame->getScreenChooser().pushSavingScreen(0);
                    sm.FUN_002be10c();
                }
            }
        }

        if (&mMinecraftGame->getScreen() == this)
        {
            Platform      &pf = Platform::getInstance();
            ScreenChooser &sc = mMinecraftGame->getScreenChooser();

            if (pf.FUN_0018a8d0())
            {
                sc.pushSdcardLandingScreen(2, 0);
            }
            else if (!m0x20D && pf.FUN_0018a510())
            {
                sc.pushSdcardLandingScreen(3, 0);
                m0x20D = 1;
            }
        }

        FUN_00675488();
        mToolTip->tick();

        *(float *)(0xA316B4 + 4) += 0.2f;

        if (mWaitRendering)
            --mWaitRendering;
    }

    // FUN_0x6778B0
    // +0x70
    void HudScreen::handlePointerPressed(bool isPressed)
    {
        if (!mHotbar->handlePointerPressed(isPressed))
            Screen::handlePointerPressed(isPressed);
    }

    // FUN_0x73D314
    // +0xA4
    bool HudScreen::absorbsInput()
    {
        return false;
    }

    // FUN_0x73D354
    // +0xAC
    bool HudScreen::isModal()
    {
        return false;
    }

    // FUN_0x73D33C
    // +0xB0
    bool HudScreen::isShowingMenu() const
    {
        return false;
    }

    // FUN_0x73D344
    // +0xB4
    bool HudScreen::shouldStealMouse()
    {
        return true;
    }

    // FUN_0x73D34C
    // +0xD4
    bool HudScreen::renderOnlyWhenTopMost()
    {
        return false;
    }

    // FUN_0x73D31C
    // +0xF4
    gstd::string HudScreen::getName()
    {
        return "hud_screen";
    }

    // FUN_0x678FD0
    // +0x110
    void HudScreen::render(int touchX, int touchY, int useScreen, float tick)
    {
        if (useScreen == UseScreen::Top)
            renderTop(tick);
        else if (useScreen == UseScreen::Bottom)
            renderBottom(touchX, touchY, tick);

        BoxedPtr::static_pointer_cast<SystemMessagesScreen>(mMinecraftGame->getScreenByName("system_messages_screen"))->renderMessages(tick, touchX, touchY, tick);
    }

    // FUN_0x6787B8
    // +0x114
    void HudScreen::setupComponents()
    {
        constexpr int top_w = AppPlatform::TOP_SCREEN_WIDTH;
        constexpr int top_h = AppPlatform::TOP_SCREEN_HEIGHT;

        mHealthGage       = gstd::make_unique<HealthGage>(mMinecraftGame, 18, 14);
        mArmorGage        = gstd::make_unique<ArmorGage>(mMinecraftGame, 18, top_h - 20);
        mHungerGage       = gstd::make_unique<HungerGage>(mMinecraftGame, 220, 14);
        mOxygenGage       = gstd::make_unique<OxygenGage>(mMinecraftGame, top_w - 18, top_w - 20);
        mExperienceBar    = gstd::make_unique<ExperienceBar>(mMinecraftGame, top_w / 2, 2);
        mCrosshair        = gstd::make_unique<Crosshair>(mMinecraftGame, top_w / 2, top_h / 2);
        mRideEntityHealth = gstd::make_unique<RideEntityHealth>(mMinecraftGame, top_w - 18, top_h - 20);
        mHorseJumpGage    = gstd::make_unique<HorseJumpGage>(mMinecraftGame, top_w / 2, top_w - 20);
        mBossHealthBar    = gstd::make_unique<BossHealthBar>(mMinecraftGame, top_w / 2, 34);
        mHotbar           = gstd::make_unique<Hotbar>(mMinecraftGame, 0, 0);
        mToolTip          = gstd::make_unique<ToolTip>(mMinecraftGame, 0, 52, AppPlatform::BOTTOM_SCREEN_WIDTH, 28, "");
        mAchievementToast = gstd::make_unique<AchievementToast>(*this, mMinecraftGame, 1, 0.f);

        createInventoryButton();
        createCraftingMenuButton();
        createPauseButton();

        mMinimapBg_Nether = gstd::make_unique<Sprite>(mMinecraftGame, 40, 96, 128, 128, ResourceLocation("textures/gui/minimap_bg_nether", 0), 0, 0, 64, 64);
        mMinimapBg        = gstd::make_unique<Sprite>(mMinecraftGame, 30, 86, 148, 148, ResourceLocation("textures/gui/minimap_bg", 0), 0, 0, 64, 64);
        mWaitRendering    = 10;
        mEffectIcons      = TexturePtr(mMinecraftGame->getTextures(), MobEffect::mEffectIcons);
    }

    // FUN_0x749A10
    // FUN_0x677044
    // +0x164
    void HudScreen::_buttonClicked(BaseButton &button)
    {
        LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();

        if (!player)
            return;

        ScreenChooser &sc = mMinecraftGame->getScreenChooser();

        u8 buttonId = button.getId();

        if (buttonId == 0)
        {
            mMinecraftGame->playSound(Util::hashCode("random.click"), 1, 1);
            mClient.handleOpenInventory();
        }
        else if (buttonId == 1)
        {
            mMinecraftGame->playSound(Util::hashCode("random.click"), 1, 1);

            if (player->isCreative())
            {
                sc.pushContainerCreativeScreen(0);
                return;
            }

            sc.pushContanerScreen(BlockPos(), 0, false);
        }
        else if (buttonId == 2)
        {
            mMinecraftGame->playSound(Util::hashCode("random.click"), 1, 1);
            sc.pushPauseScreen();
            return;
        }
    }

    // FUN_0x678350
    void HudScreen::updateItemToolTip()
    {
        gstd::string name;
        gstd::string desc;

        if (!mMinecraftGame->getGuiData().getItemDescriptions(name, desc))
            return;

        if (name.empty())
        {
            if (!desc.empty())
                mToolTip->updateText(desc);

            return;
        }

        mToolTip->updateText(name);

        if (!desc.empty())
        {
            gstd::vector<gstd::string> lines;
            Util::split(desc, '\n', &lines);

            for (auto &line : lines)
            {
                if (line.empty())
                    continue;

                mToolTip->addLine(TextCode::Gray + line + TextCode::Reset);
            }
        }
    }

    void HudScreen::updateItemToolTip_Fix()
    {
        gstd::string name;
        gstd::string desc;

        if (!mMinecraftGame->getGuiData().getItemDescriptions(name, desc))
            return;

        mToolTip->updateText(name);

        if (!desc.empty())
        {
            gstd::vector<gstd::string> lines;
            Util::split(desc, '\n', &lines);

            for (auto &line : lines)
            {
                if (line.empty())
                    continue;

                mToolTip->addLine(TextCode::Gray + line + TextCode::Reset);
            }
        }
    }

    // FUN_0x677B10
    void HudScreen::createInventoryButton()
    {
        mInventoryButton = BoxedPtr::Shared<HudButton>(gstd::make_unique<HudButton>(mMinecraftGame, 0, 208, 80, 96, 48, 4));

        ResourceLocation loc1("textures/gui/hudIcons", 0);
        ResourceLocation loc2("textures/gui/spritesheet", 0);

        mInventoryButton->configureSkin(loc1, loc2, IntRectangle(0, 0, 16, 16), IntRectangle(0, 0, 16, 16), IntRectangle(72, 184, 14, 14), IntRectangle(86, 184, 14, 14), IntRectangle(86, 184, 14, 14), 4, 4, 1, 4);
        mButtons.push_back(mInventoryButton);
    }

    // FUN_0x6778E0
    void HudScreen::createCraftingMenuButton()
    {
        mCraftingMenuButton = BoxedPtr::Shared<HudButton>(gstd::make_unique<HudButton>(mMinecraftGame, 1, 208, 132, 96, 48, 4));

        ResourceLocation loc1("textures/gui/hudIcons", 0);
        ResourceLocation loc2("textures/gui/spritesheet", 0);

        mCraftingMenuButton->configureSkin(loc1, loc2, IntRectangle(16, 0, 16, 16), IntRectangle(16, 0, 16, 16), IntRectangle(72, 184, 14, 14), IntRectangle(86, 184, 14, 14), IntRectangle(86, 184, 14, 14), 4, 4, 1, 4);
        mButtons.push_back(mCraftingMenuButton);
    }

    // FUN_0x67768C
    void HudScreen::createPauseButton()
    {
        mPauseButton = BoxedPtr::Shared<HudButton>(gstd::make_unique<HudButton>(mMinecraftGame, 2, 208, 184, 96, 48, 4));

        ResourceLocation loc1("textures/gui/spritesheet", 0);

        mPauseButton->configureSkin(loc1, loc1, IntRectangle(64, 112, 16, 16), IntRectangle(64, 112, 16, 16), IntRectangle(72, 184, 14, 14), IntRectangle(86, 184, 14, 14), IntRectangle(86, 184, 14, 14), 4, 4, 1, 4);
        mButtons.push_back(mPauseButton);
    }

    // FUN_0x676F34
    void HudScreen::renderTop(float tick)
    {
        if (mWaitRendering)
            return;

        ShaderColor::currentShaderColor.setColor(Color::WHITE);
        mHealthGage->render(tick);
        mArmorGage->render(tick);
        mHungerGage->render(tick);
        mOxygenGage->render(tick);
        mExperienceBar->render(tick);
        mRideEntityHealth->render(tick);
        mHorseJumpGage->render(tick);
        mCrosshair->render(tick);
        mBossHealthBar->render(tick);
        mAchievementToast->render(tick);
        reinterpret_cast<void (*)(HudScreen *)>(0x677248)(this);    // renderEffects();
    }

    // LocalPlayer *p = mMinecraftGame->getPrimaryLocalPlayer();
    // reinterpret_cast<void (*)(HudScreen *, int, int)>(0x6762BC)(this, touchX, touchY);

    // FUN_0x6762BC
    void HudScreen::renderBottom(int touchX, int touchY, float tick)
    {
        if (mWaitRendering)
            return;

        ShaderColor::currentShaderColor.setColor(Color::WHITE);
        GuiComponent::fill(0, 0x29, AppPlatform::BOTTOM_SCREEN_WIDTH, AppPlatform::BOTTOM_SCREEN_HEIGHT, *(Color *)0xB16C38);
        mHotbar->render(tick);
        mToolTip->render(tick);
        mInventoryButton->render(mMinecraftGame, touchX, touchY);
        mCraftingMenuButton->render(mMinecraftGame, touchX, touchY);
        mPauseButton->render(mMinecraftGame, touchX, touchY);
        renderMap();
    }

    void HudScreen::renderMap()
    {
        mMinimapBg->render();

        LocalPlayer *player    = mMinecraftGame->getPrimaryLocalPlayer();
        int          dimension = player->getLastDimensionId();

        /*
        PlayerInventoryProxy &supplies = player->getSupplies();
        ItemInstance         &item     = supplies.getItem(supplies.getSelectedSlot().mIndex, 0);
        if (item.getId() == (int)ItemId::map && !(item.getAuxValue() == 3 || item.getAuxValue() == 4 ))
        {
            int map_index = item.mNbt->getInt("map_name_index");
            _renderMap(player, map_index);
            renderStructure(player, map_index);
            return;
        }
        else
        */

        if (dimension == 0 || dimension == 2)
            _renderMap(player, m0x1EC);
        else
            renderNether(player);

        renderStructure(player, m0x1F0);
    }

    void HudScreen::renderNether(LocalPlayer *player)
    {
        mMinimapBg_Nether->render();

        MatrixStack::Ref ref1 = MatrixStack::View.push();
        MatrixStack::Ref ref2 = MatrixStack::View.push();
        (*ref2).translate(Vec3<float>(104, 160, 0));
        (*ref2).rotate((*(float *)(0xA316B4 + 4) * 360) * 0.0625f, Vec3<float>(0, 0, 1));
        (*ref2).scale(4, 4, 3);
        (*ref2).translate(Vec3<float>(-0.125f, 0.125f, 0));

        ItemInstance *maps  = reinterpret_cast<ItemInstance *(*)(Player *)>(0x606924)(player);
        UniqueID      uuid  = maps[m0x1EC].getMapUUID();
        Level        &level = player->getLevel();

        int idx = 0;
        if (level.doesMapExist(uuid))
        {
            MapItemSavedData *mapdata = level.getMapSavedData(uuid);

            if (reinterpret_cast<int (*)(Level *)>(0x7211F8)(&level) || mapdata->m0x3C.size() > 0)
                idx = 2 - level.isClientSide();    // idx = level.isClientSide() ? 1 : 2;
        }

        int          col = idx % 4;
        int          row = 0;
        float        u0  = col * 0.25f;
        float        v0  = row * 0.25f;
        float        u1  = (col + 1) * 0.25f;
        float        v1  = (row + 1) * 0.25f;
        Tessellator &t   = Tessellator::instance;
        t.beginOverride();
        t.normal(*(Vec3<float> *)0xB0E320);
        t.vertexUV(-1, 1, -0.001f, u0, v0);
        t.vertexUV(1, 1, -0.001f, u1, v0);
        t.vertexUV(1, -1, -0.001f, u1, v1);
        t.vertexUV(-1, -1, -0.001f, u0, v1);
        m0x15C = t.endOverride(nullptr, false);
        m0x15C.render(m0x1C0, m0x1CC, 0, 0);
    }

    void HudScreen::renderStructure(LocalPlayer *player, int map_index)
    {
        bool hasItemType3 = false;
        bool hasItemType4 = false;

        PlayerInventoryProxy &supplies = player->getSupplies();
        for (int i = 9; i < 0x12; ++i)
        {
            ItemInstance &item = supplies.getItem(i, 0);

            if (item.getAuxValue() == 3)
                hasItemType3 = true;

            if (item.getAuxValue() == 4)
                hasItemType4 = true;
        }

        if ((hasItemType3 || hasItemType4) && player->getLastDimensionId() == 0)
        {
            ItemInstance *maps = reinterpret_cast<ItemInstance *(*)(Player *)>(0x606924)(player);
            for (int i = 0; i < 0x10; ++i)
            {
                UniqueID uuid  = maps[i].getMapUUID();
                Level   &level = player->getLevel();

                if (level.doesMapExist(uuid))
                {
                    MapItemSavedData *mapdata = level.getMapSavedData(uuid);
                    for (auto &data : mapdata->m0x3C)
                    {
                        MapItemSavedData::MapDecorationData &decData = (*data.m0x20);

                        if ((hasItemType3 && decData.m0x4 == 15) || (hasItemType4 && decData.m0x4 == 14))
                        {
                            int _x = 64.f + decData.mX * 0.5f + 40.f;
                            int _y = 64.f + decData.mY * 0.5f + 96.f;
                            if (map_index != i)
                            {
                                if (map_index == -1)
                                    map_index = level.m0x1738;

                                if ((i / 4) != (map_index / 4))
                                {
                                    if (i > map_index)
                                        _y = 224;
                                    else
                                        _y = 96;
                                }

                                if ((i % 4) > (map_index % 4))
                                    _x = 168;
                                else if ((i % 4) < (map_index % 4))
                                    _x = 40;
                            }

                            MatrixStack::Ref ref1 = MatrixStack::View.push();
                            MatrixStack::Ref ref2 = MatrixStack::View.push();
                            (*ref2).translate(Vec3<float>(_x, _y, 0));
                            (*ref2).rotate((decData.mRot * 360) * 0.0625f, 0, 0, 1);
                            (*ref2).scale(4, 4, 3);
                            (*ref2).translate(Vec3<float>(-0.125f, 0.125f, 0));
                            int          col = decData.m0x4 % 4;
                            int          row = decData.m0x4 / 4;
                            float        u0  = col * 0.25f;
                            float        v0  = row * 0.25f;
                            float        u1  = (col + 1) * 0.25f;
                            float        v1  = (row + 1) * 0.25f;
                            Tessellator &t   = Tessellator::instance;
                            t.beginOverride();
                            t.normal(*(Vec3<float> *)0xB0E320);
                            t.vertexUV(-1, 1, -0.001f, u0, v0);
                            t.vertexUV(1, 1, -0.001f, u1, v0);
                            t.vertexUV(1, -1, -0.001f, u1, v1);
                            t.vertexUV(-1, -1, -0.001f, u0, v1);
                            m0x15C = t.endOverride(nullptr, false);
                            m0x15C.render(m0x1C0, m0x1CC, 0, 0);
                        }
                    }
                }
            }
        }
    }

    void HudScreen::_renderMap(LocalPlayer *player, int map_index)
    {
        if (m0xD8[map_index])
            m0xD8[map_index]->render();

        ItemInstance *maps  = reinterpret_cast<ItemInstance *(*)(Player *)>(0x606924)(player);
        UniqueID      uuid  = maps[map_index].getMapUUID();
        Level        &level = player->getLevel();
        if (level.doesMapExist(uuid))
        {
            UniqueID uniqueId;
            Entity  *e;
            bool     changed;

            for (auto &data : level.mPlayerList)
            {
                if (data.second.mUniqueId != player->getUniqueID())
                {
                    changed  = true;
                    uniqueId = data.second.mUniqueId;
                }
            }
            if (changed)
            {
                e = level.fetchEntity(uniqueId.raw, false);
            }

            MapItemSavedData *mapdata = level.getMapSavedData(uuid);
            for (auto &data : mapdata->m0x3C)
            {
                MapItemSavedData::MapDecorationData &decData = (*data.m0x20);
                if (decData.m0x4 != 14 && decData.m0x4 != 15)
                {

                    if (!level.isClientSide() || e || decData.m0x4 != 2)
                    {
                        if (changed && e)
                        {
                            if (level.isClientSide())
                            {
                                if (decData.m0x4 == 2)
                                {
                                    if (e->getLastDimensionId() != player->getLastDimensionId())
                                        continue;
                                }
                            }
                            else if (decData.m0x4 == 1)
                            {
                                if (e->getLastDimensionId() != player->getLastDimensionId())
                                    continue;
                            }
                        }

                        MatrixStack::Ref ref1 = MatrixStack::View.push();
                        MatrixStack::Ref ref2 = MatrixStack::View.push();
                        float            x    = 64.f + decData.mX * 0.5f + 40.f;
                        float            y    = 64.f + decData.mY * 0.5f + 96.f;
                        (*ref2).translate(Vec3<float>(x, y, 0));
                        (*ref2).rotate((decData.mRot * 360) * 0.0625f, Vec3<float>(0, 0, 1));
                        (*ref2).scale(4, 4, 3);
                        (*ref2).translate(Vec3<float>(-0.125f, 0.125f, 0));
                        Tessellator &t = Tessellator::instance;
                        t.beginOverride();
                        t.normal(*(Vec3<float> *)0xB0E320);
                        int   col = decData.m0x4 % 4;
                        int   row = decData.m0x4 / 4;
                        float u0  = col * 0.25f;
                        float v0  = row * 0.25f;
                        float u1  = (col + 1) * 0.25f;
                        float v1  = (row + 1) * 0.25f;
                        t.vertexUV(-1, 1, -0.001f, u0, v0);
                        t.vertexUV(1, 1, -0.001f, u1, v0);
                        t.vertexUV(1, -1, -0.001f, u1, v1);
                        t.vertexUV(-1, -1, -0.001f, u0, v1);
                        m0x15C = t.endOverride(nullptr, false);
                        m0x15C.render(m0x1C0, m0x1CC, 0, 0);
                    }
                }
            }
        }
    }

    void HudScreen::FUN_00675488()
    {
        LocalPlayer *player   = mMinecraftGame->getPrimaryLocalPlayer();
        Level       &level    = player->getLevel();
        bool         isClient = level.isClientSide();

        if (isClient)
        {
            if (player->m0x1159 == 0)
            {
                FUN_00675e5c();
            }

            Vec3<float>  &pos  = player->getPos();
            float         posX = pos.x;
            float         posZ = pos.z;
            ItemInstance *maps = reinterpret_cast<ItemInstance *(*)(Player *)>(0x606924)(player);

            for (int i = 0; i < 0x10; ++i)
            {
                ItemInstance *currentMap = maps + i;
                UniqueID      uuid       = currentMap->getMapUUID();

                if (level.doesMapExist(uuid))
                {
                    MapItemSavedData *mapData = level.getMapSavedData(uuid);

                    float minX = mapData->m0xC - 0x100;
                    float maxX = mapData->m0xC + 0x100;
                    float minZ = mapData->m0x14 - 0x100;
                    float maxZ = mapData->m0x14 + 0x100;

                    if (posX >= minX && posX <= maxX && posZ >= minZ && posZ <= maxZ)
                    {
                        int dimension = player->getLastDimensionId();
                        if (dimension == 0)
                        {
                            m0x1F0 = i;
                            m0x1EC = i;
                            break;
                        }

                        if (level.doesMapExist((currentMap + 0x10)->getMapUUID()))
                        {
                            m0x1F0 = i + 0x10;
                            m0x1EC = i + 0x10;
                            break;
                        }
                    }
                }
            }

            for (int i = 0; i < 0x20; ++i)
            {
                UniqueID uuid = maps[i].getMapUUID();

                if (level.doesMapExist(uuid))
                {
                    if (m0xD8[i] == nullptr)
                    {
                        MapItemSavedData *mapData = level.getMapSavedData(uuid);
                        mapData->m0x38            = 1;

                        gstd::string savedString(mapData->m0x8);
                        m0x230.push_back(savedString);
                        ResourceLocation loc(gstd::string("map/" + savedString).c_str(), 1);

                        mMinecraftGame->getTextures().addEmptyTexture(loc, 128, 128);
                        m0xD8[i] = gstd::make_unique<Sprite>(mMinecraftGame, 40, 96, 128, 128, loc, 0, 0, 128, 128);
                    }
                }
            }

            for (int i = 0; i < 0x20; ++i)
            {
                maps[i].FUN_001d0de0(&level, player, 0, 1);
            }

            int dimension = player->getLastDimensionId();
            if (dimension == 0 || dimension == 2)
            {
                UniqueID uuid = maps[m0x1EC].getMapUUID();

                if (level.doesMapExist(uuid))
                {
                    MapItemSavedData *mapData = level.getMapSavedData(uuid);
                    if (mapData->m0x4 || m0x1F4)
                    {
                        m0x1F4 = 0;
                        reinterpret_cast<void (*)(HudScreen *)>(0x677574)(this);
                        mapData->m0x4 = 0;
                    }
                }
            }
        }
        else
        {
            if (m0xD8[m0x1EC] == nullptr)
            {
                FUN_00675e5c();
            }

            LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer();
            Level       &level  = player->getLevel();
            Vec3<float> &pos    = player->getPos();
            float        posX   = pos.x;
            float        posZ   = pos.z;

            bool f1 = false;
            bool f2 = false;
            level.forEachPlayer([&f1](Player *p) {
                if (p->getLastDimensionId() == 0)
                    f1 = true;

                return true;
            });
            level.forEachPlayer([&f2](Player *p) {
                if (p->getLastDimensionId() == 1)
                    f2 = true;

                return true;
            });

            if (f1 || f2)
            {
                ItemInstance *maps = reinterpret_cast<ItemInstance *(*)(Player *)>(0x00606924)(player);

                for (int i = 0; i < 0x10; ++i)
                {
                    UniqueID uuid1 = maps[i].getMapUUID();

                    if (level.doesMapExist(uuid1))
                    {
                        MapItemSavedData *serverData = level.getMapSavedData(uuid1);

                        float minX = serverData->m0xC - 0x100;
                        float maxX = serverData->m0xC + 0x100;
                        float minZ = serverData->m0x14 - 0x100;
                        float maxZ = serverData->m0x14 + 0x100;

                        if (posX >= minX && posX <= maxX && posZ >= minZ && posZ <= maxZ)
                        {
                            int dimension = player->getLastDimensionId();
                            if (dimension == 0)
                            {
                                m0x1F0 = i;
                                m0x1EC = i;
                                break;
                            }

                            if (level.doesMapExist(maps[i + 0x10].getMapUUID()))
                            {
                                m0x1F0 = i + 0x10;
                                m0x1EC = i + 0x10;
                                break;
                            }
                        }
                    }
                }

                for (int i = 0; i < 0x20; ++i)
                {
                    maps[i].FUN_001d0de0(&level, player, 0, 1);
                }

                int dimension = player->getLastDimensionId();
                if (dimension == 0 || dimension == 2)
                {
                    UniqueID uuid = maps[m0x1EC].getMapUUID();

                    if (level.doesMapExist(uuid))
                    {
                        MapItemSavedData *mapData = level.getMapSavedData(uuid);
                        if (mapData->m0x4 || m0x1F4)
                        {
                            m0x1F4 = 0;
                            reinterpret_cast<void (*)(HudScreen *)>(0x00677574)(this);
                            mapData->m0x4 = 0;
                        }
                    }
                }
            }
        }
    }

    void HudScreen::FUN_00675e5c()
    {
        LocalPlayer  *player = mMinecraftGame->getPrimaryLocalPlayer();
        ItemInstance *maps   = reinterpret_cast<ItemInstance *(*)(Player *)>(0x606924)(player);
        Level        &level  = player->getLevel();

        if (!level.isClientSide())
        {
            for (int i = 0; i < 32; ++i)
            {
                gstd::string &s = level.getMapSavedData(maps[i].getMapUUID())->m0x8;
                m0x230.push_back(s);
                ResourceLocation loc(("map/" + s).c_str(), 1);
                mMinecraftGame->getTextures().addEmptyTexture(loc, 128, 128);
                m0xD8[i] = gstd::make_unique<Sprite>(mMinecraftGame, 40, 96, 128, 128, loc, 0, 0, 128, 128);
            }
        }
        else
        {
            for (int i = 0; i < 32; ++i)
            {
                level.requestMapInfo(maps[i].getMapUUID().raw);
            }
        }
    }
}    // namespace MC3DSPluginFramework