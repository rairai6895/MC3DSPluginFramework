#include "BossHealthBar.hpp"
#include "Minecraft/Common/Client/Game/MinecraftGame.hpp"
#include "Minecraft/Common/Client/Gui/GuiData.hpp"
#include "Minecraft/Common/Client/Player/LocalPlayer.hpp"
#include "Minecraft/Common/World/Level/Level.hpp"
#include "Minecraft/src-deps/Renderer/MatrixStack.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x21E358
    BossHealthBar::BossHealthBar(MinecraftGame *minecraftGame, int x, int y) :
        HudComponent(mMinecraftGame, x, y),
        mBaseY(y),
        mHasBoss(false),
        mHasWither(false),
        mHasEnderDragon(false),
        mWitherUniqueId(-1ULL),
        mEnderDragonUniqueID(-1ULL)
    {
        mMinecraftGame->getPrimaryLocalPlayer()->getLevel().addBossListener(this);

        *(bool *)0xA33739 = true;
        *(bool *)0xA33A00 = true;
    }

    BossHealthBar::~BossHealthBar()
    {
        if (LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer())
            player->getLevel().removeBossListener(this);
    }

    // FUN_0x21DE5C
    // +0x8
    void BossHealthBar::tick()
    {
        if (!mHasBoss || !mPlayer)
            return;

        int   targetY    = mBaseY;
        float absorption = mPlayer->getAttributeInstance(Attribute::Absorption).getCurrentValue();
        float health     = mPlayer->getAttributeInstance(Attribute::Health).getMaxValue();

        float totalHealth = health + absorption;
        int   healthInt   = totalHealth;
        if (totalHealth != healthInt)
        {
            healthInt += 1;
        }

        if (healthInt / 2 > 10)
        {
            targetY += 0x14;
        }

        if (mY != targetY)
        {
            mY = targetY;
            reinterpret_cast<void (*)(BossHealthBar *)>(0x21DA30)(this);
        }
    }

    // FUN_0x21DF24
    // +0xC
    void BossHealthBar::render(float tick)
    {
        if (!mHasBoss)
            return;

        if (mHasEnderDragon)
            if (LocalPlayer *player = mMinecraftGame->getPrimaryLocalPlayer())
                if (player->getLastDimensionId() != 2)
                    return;

        HudComponent::render(mMinecraftGame->getGuiData().getIcons(), mVertex);

        float textX = mX - mTextWidth / 2;
        float textY = mY + 15;

        MatrixStack::Ref ref = MatrixStack::View.push();
        (*ref).translate(textX, textY, 0);
        (*ref).scale(*reinterpret_cast<Vec3<float> *>(0xB17278));

        mMinecraftGame->getDefaultFont().drawWithShadow(mDisplayName, 0.f, 0.f, Color::WHITE, 0);
    }

    // FUN_0x74A0A0
    // +0x8
    void BossHealthBar::onBossEvent(int eventType, Entity *boss, u64 bossUniqueId)
    {
        bool isWither = boss->hasType((int)EntityId::Wither);
        bool isDragon = boss->hasType((int)EntityId::Ender_Dragon);

        if (eventType == 0)
        {
            if (isWither)
            {
                mHasWither      = true;
                mWitherUniqueId = bossUniqueId;
            }
            else if (isDragon)
            {
                mHasEnderDragon      = true;
                mEnderDragonUniqueID = bossUniqueId;
            }
            mHasBoss = true;
        }
        else if (eventType == 2)
        {
            if (bossUniqueId == mWitherUniqueId)
            {
                mHasWither      = false;
                mWitherUniqueId = -1ULL;

                if (mHasEnderDragon)
                    FUN_0021dc44(mEnderDragonUniqueID);
            }
            else if (bossUniqueId == mEnderDragonUniqueID)
            {
                mHasEnderDragon      = false;
                mEnderDragonUniqueID = -1ULL;

                if (mHasWither)
                    FUN_0021dc44(mWitherUniqueId);
            }

            mHasBoss = (mHasWither || mHasEnderDragon);
        }
        else if (eventType == 4)
        {
            if (isWither)
            {
                mHasWither      = true;
                mWitherUniqueId = bossUniqueId;
            }
            else if (isDragon)
            {
                mHasEnderDragon      = true;
                mEnderDragonUniqueID = bossUniqueId;
            }

            FUN_0021dc44(bossUniqueId);
        }
    }

    void BossHealthBar::FUN_0021dc44(u64 uniqueId)
    {
        Level  &level = mPlayer->getLevel();
        Entity *e     = level.fetchEntity(uniqueId, false);

        if (e)
        {
            gstd::string &name = e->getCustomName();

            if (!name.empty())
            {
                mDisplayName = name;
            }
            else
            {
                if (e->hasType((int)EntityId::Ender_Dragon))
                    mDisplayName = I18n::get("entity.ender_dragon.name");

                if (e->hasType((int)EntityId::Wither))
                    mDisplayName = I18n::get("entity.wither.name");
            }

            Mob *m     = reinterpret_cast<Mob *>(m);
            mAmount    = m->getHealth() / m->getMaxHealth();
            mTextWidth = mMinecraftGame->getDefaultFont().getTextWidth(mDisplayName, false, 1.f);

            reinterpret_cast<void (*)(BossHealthBar *)>(0x21DA30)(this);
        }
    }
}    // namespace MC3DSPluginFramework