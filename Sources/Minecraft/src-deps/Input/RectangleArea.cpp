#include "RectangleArea.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x23AAA0
    RectangleArea::RectangleArea() :
        x0(0), x1(0), y0(0), y1(0) {}

    // FUN_0x23A9D4
    RectangleArea::RectangleArea(float x0, float y0, float x1, float y1, bool checkForValidity) :
        x0(x0), x1(x1), y0(y0), y1(y1)
    {
        ASSERT((x0 <= x1 && y0 <= y1) || (checkForValidity == false), "Invalid rectangle area");
    }

    // FUN_0x6C323C
    bool RectangleArea::isInside(float x, float y)
    {
        return x >= x0 && x <= x1 && y >= y0 && y <= y1;
    }
}    // namespace MC3DSPluginFramework