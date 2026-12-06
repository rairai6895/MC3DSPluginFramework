#pragma once

#include "Gui/Font.hpp"
#include "Minecraft/Common/Client/Renderer/Renderer/Tessellator.hpp"
#include "Minecraft/src-deps/Core/Math/Color.hpp"

namespace MC3DSPluginFramework
{
    namespace UseScreen
    {
        enum : int {
            Top    = 64,
            Bottom = 128,

            Both = Top | Bottom,
        };
    }    // namespace UseScreen

    class GuiComponent
    {
    public:
        struct Materials
        {
            static inline MaterialPtr *materials            = (MaterialPtr *)0xABFC80;
            static inline MaterialPtr &ui_textured          = materials[0];
            static inline MaterialPtr &ui_fill_gradient     = materials[2];
            static inline MaterialPtr &ui_texture_and_color = materials[3];
        };

        struct Textures
        {
            static inline TexturePtr &textures_gui_gui         = *(TexturePtr *)0xABFCD4;
            static inline TexturePtr &textures_gui_spritesheet = *(TexturePtr *)0xABFD34;
        };

        // FUN_0x1CA098
        GuiComponent()          = default;
        virtual ~GuiComponent() = default;

        void fill(float x1, float y1, float x2, float y2, const Color &color);
        void fill(int x1, int y1, int x2, int y2, const Color &color);
        void fillGradient(int x1, int y1, int x2, int y2, const Color &color1, const Color &color2);
        void outline(int x1, int y1, int x2, int y2, const Color &color, int offset);
        void drawCenteredString(Font *font, gstd::string str, int x, int y, const Color &color, bool unknown);

        void blit(TexturePtr &texturePtr, int x, int y, int u, int v, int width, int height, int texWidth, int texHeight, MaterialPtr *materialPtr);

        void rectUV(float x, float y, float w, float h, float u, float v, float uw, float vh, float texW, float texH);

        static GuiComponent &getInstance();
        MaterialPtr         &getMaterialPtr(int index);

        // Original Helpers

        void drawRect(int x, int y, int w, int h, const Color &color);
        void drawGradientRect(int x, int y, int w, int h, const Color &color1, const Color &color2);

    private:
        static inline gstd::unique_ptr<GuiComponent> &mInstance = *(gstd::unique_ptr<GuiComponent> *)0xA3145C;
    };

}    // namespace MC3DSPluginFramework