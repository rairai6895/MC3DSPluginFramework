#include "SavedData.hpp"

namespace MC3DSPluginFramework
{
    SavedData::SavedData(UniqueID uuid) :
        m0x8(gstd::to_string(uuid.raw))
    {
    }
}    // namespace MC3DSPluginFramework