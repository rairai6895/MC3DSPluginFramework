#include "GuiElementContainer.hpp"

namespace MC3DSPluginFramework
{
    GuiElementContainer::GuiElementContainer(bool active, bool visible, int x, int y, int w, int h) :
        GuiElement(active, visible, x, y, w, h, UseScreen::Both)
    {
        mUnk2 = x;
        mUnk3 = y;
    }

    // FUN_0x3BFBF8
    // +0x18
    void GuiElementContainer::Unknown3(MinecraftGame *minecraftGame)
    {
        for (auto &c : mChildren)
            c->Unknown3(minecraftGame);
    }

    // FUN_0x3BFC40
    // +0x1C
    void GuiElementContainer::render(MinecraftGame *minecraftGame, int touchX, int touchY)
    {
        GuiElement::render(minecraftGame, touchX, touchY);

        for (auto &c : mChildren)
            c->render(minecraftGame, touchX, touchY);
    }

    // FUN_0x3BFE9C
    // +0x20
    void GuiElementContainer::Unknown5(MinecraftGame *minecraftGame, int touchX, int touchY)
    {
        for (auto &c : mChildren)
            if (c->suppressOtherGUI())
                c->Unknown5(minecraftGame, touchX, touchY);
    }

    // FUN_0x3BF9C4
    // +0x24
    void GuiElementContainer::Unknown6()
    {
        for (auto &c : mChildren)
        {
            c->mX += (mX - mUnk2);
            c->mY += (mY - mUnk3);
            c->Unknown6();
        }

        mUnk2 = mX;
        mUnk3 = mY;
    }

    // FUN_0x3BF968
    // +0x28
    bool GuiElementContainer::pointerPressed(MinecraftGame *minecraftGame, int touchX, int touchY)
    {
        for (auto &c : mChildren)
            if (c->pointerPressed(minecraftGame, touchX, touchY))
                return true;

        return false;
    }

    // FUN_0x3BFA40
    // +0x2C
    bool GuiElementContainer::pointerReleased(MinecraftGame *minecraftGame, int touchX, int touchY)
    {
        for (auto &c : mChildren)
            if (c->pointerReleased(minecraftGame, touchX, touchY))
                return true;

        return false;
    }

    // FUN_0x3BFAE4
    // +0x30
    void GuiElementContainer::focusedMouseClicked(MinecraftGame *minecraftGame, int touchX, int touchY)
    {
        for (auto &c : mChildren)
            if (c->suppressOtherGUI())
                c->focusedMouseClicked(minecraftGame, touchX, touchY);
    }

    // FUN_0x3BFB90
    // +0x34
    void GuiElementContainer::focusedMouseReleased(MinecraftGame *minecraftGame, int x, int y)
    {
        for (auto &c : mChildren)
            if (c->suppressOtherGUI())
                c->focusedMouseReleased(minecraftGame, x, y);
    }

    // FUN_0x3BFB4C
    // +0x3C
    void GuiElementContainer::handleButtonRelease(MinecraftGame *minecraftGame, int p2)
    {
        for (auto &c : mChildren)
            c->handleButtonRelease(minecraftGame, p2);
    }

    // FUN_0x3BF91C
    // +0x40
    void GuiElementContainer::handleTextChar(MinecraftGame *minecraftGame, const gstd::string &p1, bool p2)
    {
        for (auto &c : mChildren)
            c->handleTextChar(minecraftGame, p1, p2);
    }

    // FUN_0x3BF8C0
    // +0x48
    bool GuiElementContainer::backPressed(MinecraftGame *minecraftGame, int p2)
    {
        bool res = false;

        for (auto &c : mChildren)
            if (c->backPressed(minecraftGame, p2))
                res = true;

        return res;
    }

    // FUN_0x3BFA9C
    // +0x54
    bool GuiElementContainer::suppressOtherGUI()
    {
        for (auto &c : mChildren)
            if (c->suppressOtherGUI())
                return true;

        return false;
    }

    // FUN_0x6FEF00
    // +0x7C
    bool GuiElementContainer::hasChildren()
    {
        return true;
    }

    // FUN_0x3BFC94
    // +0x80
    void GuiElementContainer::addChild(BoxedPtr::Shared<GuiElement> element, bool p2)
    {
        ASSERT(std::find(mChildren.begin(), mChildren.end(), element) == mChildren.end(), "The element is already a child");

        element->mX += this->mX;
        element->mY += this->mY;
        mChildren.push_back(element);
        mUnk1.push_back(p2);
    }

    // FUN_0x3BF7E4
    // +0x84
    void GuiElementContainer::addChild(GuiElement *element, bool p2)
    {
        element->mX += this->mX;
        element->mY += this->mY;
        mChildren.push_back(BoxedPtr::Shared(element));
        mUnk1.push_back(p2);
    }

    // FUN_0x3BFDB4
    // +0x8C
    void GuiElementContainer::clearChildren()
    {
        mChildren.clear();
        mUnk1.clear();
    }
}    // namespace MC3DSPluginFramework