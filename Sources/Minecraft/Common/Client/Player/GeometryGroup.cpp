#include "GeometryGroup.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x21A94C
    GeometryGroup::GeometryGroup(ResourcePackManager *resourcePackManager) :
        mResourcePackManager(resourcePackManager),
        m0x24(0),
        m0x28(0),
        m0x2C(0),
        m0x30(0)
    {
    }

    GeometryGroup::~GeometryGroup()
    {
        reinterpret_cast<GeometryGroup *(*)(GeometryGroup *)>(0x21AC94)(this);
    }
}    // namespace MC3DSPluginFramework