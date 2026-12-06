#pragma once

#include "Minecraft/gstd/gstd_alloc.hpp"
#include "Minecraft/gstd/gstd_map.hpp"
#include "Minecraft/gstd/gstd_multimap.hpp"
#include "Minecraft/gstd/gstd_vector.hpp"
#include <types.h>

namespace MC3DSPluginFramework
{
    template <size_t size = 1>
    class unknown_t
    {
        USE_GAME_ALLOCATOR
    public:
        unknown_t() = default;

    private:
        std::byte mField[size ? size : 1];
    };

    using DataID = u8;

    using ChunkState       = int;
    using TerrainDataState = int;

    using unknown_vector_t   = gstd::vector<unknown_t<>>;
    using unknown_map_t      = gstd::map<unknown_t<>, unknown_t<>>;
    using unknown_multimap_t = gstd::multimap<unknown_t<>, unknown_t<>>;

}    // namespace MC3DSPluginFramework