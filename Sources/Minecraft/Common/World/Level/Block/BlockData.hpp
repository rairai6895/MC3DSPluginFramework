#pragma once

#include "Minecraft/Common/CommonTypes.hpp"
#include <algorithm>

namespace MC3DSPluginFramework
{
    enum class BlockId : u8 {
        air                           = 0,
        stone                         = 1,
        grass                         = 2,
        dirt                          = 3,
        cobblestone                   = 4,
        planks                        = 5,
        sapling                       = 6,
        bedrock                       = 7,
        flowing_water                 = 8,
        water                         = 9,
        flowing_lava                  = 10,
        lava                          = 11,
        sand                          = 12,
        gravel                        = 13,
        gold_ore                      = 14,
        iron_ore                      = 15,
        coal_ore                      = 16,
        log                           = 17,
        leaves                        = 18,
        sponge                        = 19,
        glass                         = 20,
        lapis_ore                     = 21,
        lapis_block                   = 22,
        dispenser                     = 23,
        sandstone                     = 24,
        noteblock                     = 25,
        tile_bed                      = 26,
        golden_rail                   = 27,
        detector_rail                 = 28,
        sticky_piston                 = 29,
        web                           = 30,
        tallgrass                     = 31,
        deadbush                      = 32,
        piston                        = 33,
        pistonArmCollision            = 34,
        wool                          = 35,
        tile_36                       = 36,
        yellow_flower                 = 37,
        red_flower                    = 38,
        brown_mushroom                = 39,
        red_mushroom                  = 40,
        gold_block                    = 41,
        iron_block                    = 42,
        tile_double_stone_slab        = 43,
        double_stone_slab             = 44,
        brick_block                   = 45,
        tnt                           = 46,
        bookshelf                     = 47,
        mossy_cobblestone             = 48,
        obsidian                      = 49,
        torch                         = 50,
        fire                          = 51,
        mob_spawner                   = 52,
        oak_stairs                    = 53,
        chest                         = 54,
        redstone_wire                 = 55,
        diamond_ore                   = 56,
        diamond_block                 = 57,
        crafting_table                = 58,
        tile_wheat                    = 59,
        farmland                      = 60,
        furnace                       = 61,
        lit_furnace                   = 62,
        standing_sign                 = 63,
        tile_wooden_door              = 64,
        ladder                        = 65,
        rail                          = 66,
        stone_stairs                  = 67,
        wall_sign                     = 68,
        lever                         = 69,
        stone_pressure_plate          = 70,
        tile_iron_door                = 71,
        wooden_pressure_plate         = 72,
        redstone_ore                  = 73,
        lit_redstone_ore              = 74,
        unlit_redstone_torch          = 75,
        redstone_torch                = 76,
        stone_button                  = 77,
        snow_layer                    = 78,
        ice                           = 79,
        snow                          = 80,
        cactus                        = 81,
        clay                          = 82,
        tile_reeds                    = 83,
        tile_84                       = 84,
        fence                         = 85,
        pumpkin                       = 86,
        netherrack                    = 87,
        soul_sand                     = 88,
        glowstone                     = 89,
        portal                        = 90,
        lit_pumpkin                   = 91,
        tile_cake                     = 92,
        unpowered_repeater            = 93,
        powered_repeater              = 94,
        invisibleBedrock              = 95,
        trapdoor                      = 96,
        monster_egg                   = 97,
        stonebrick                    = 98,
        brown_mushroom_block          = 99,
        red_mushroom_block            = 100,
        iron_bars                     = 101,
        glass_pane                    = 102,
        melon_block                   = 103,
        pumpkin_stem                  = 104,
        melon_stem                    = 105,
        vine                          = 106,
        fence_gate                    = 107,
        brick_stairs                  = 108,
        stone_block_stairs            = 109,
        mycelium                      = 110,
        waterlily                     = 111,
        nether_brick                  = 112,
        nether_brick_fence            = 113,
        nether_brick_stairs           = 114,
        tile_nether_wart              = 115,
        enchanting_table              = 116,
        brewingStandBlock             = 117,
        tile_cauldron                 = 118,
        end_portal                    = 119,
        portal_frame                  = 120,
        end_stone                     = 121,
        dragon_egg                    = 122,
        redstone_lamp                 = 123,
        lit_redstone_lamp             = 124,
        dropper                       = 125,
        activator_rail                = 126,
        cocoa                         = 127,
        sandstone_stairs              = 128,
        emerald_ore                   = 129,
        ender_chest                   = 130,
        tripwire_hook                 = 131,
        tripWire                      = 132,
        emerald_block                 = 133,
        spruce_stairs                 = 134,
        birch_stairs                  = 135,
        jungle_stairs                 = 136,
        command_block                 = 137,
        beacon                        = 138,
        cobblestone_wall              = 139,
        tile_flower_pot               = 140,
        carrots                       = 141,
        potatoes                      = 142,
        wooden_button                 = 143,
        tile_skull                    = 144,
        anvil                         = 145,
        trapped_chest                 = 146,
        light_weighted_pressure_plate = 147,
        heavy_weighted_pressure_plate = 148,
        unpowered_comparator          = 149,
        powered_comparator            = 150,
        daylight_detector             = 151,
        redstone_block                = 152,
        quartz_ore                    = 153,
        tile_hopper                   = 154,
        quartz_block                  = 155,
        quartz_stairs                 = 156,
        double_wooden_slab            = 157,
        wooden_slab                   = 158,
        stained_hardened_clay         = 159,
        stained_glass_pane            = 160,
        leaves2                       = 161,
        log2                          = 162,
        acacia_stairs                 = 163,
        dark_oak_stairs               = 164,
        slime                         = 165,
        tile_166                      = 166,
        iron_trapdoor                 = 167,
        prismarine                    = 168,
        seaLantern                    = 169,
        hay_block                     = 170,
        carpet                        = 171,
        hardened_clay                 = 172,
        coal_block                    = 173,
        packed_ice                    = 174,
        double_plant                  = 175,
        tile_176                      = 176,
        tile_177                      = 177,
        daylight_detector_inverted    = 178,
        red_sandstone                 = 179,
        red_sandstone_stairs          = 180,
        tile_double_stone_slab2       = 181,
        double_stone_slab2            = 182,
        spruce_fence_gate             = 183,
        birch_fence_gate              = 184,
        jungle_fence_gate             = 185,
        dark_oak_fence_gate           = 186,
        acacia_fence_gate             = 187,
        repeating_command_block       = 188,
        chain_command_block           = 189,
        tile_190                      = 190,
        tile_191                      = 191,
        tile_192                      = 192,
        tile_spruce_door              = 193,
        tile_birch_door               = 194,
        tile_jungle_door              = 195,
        tile_acacia_door              = 196,
        tile_dark_oak_door            = 197,
        grass_path                    = 198,
        tile_frame                    = 199,
        chorus_flower                 = 200,
        purpur_block                  = 201,
        tile_202                      = 202,
        purpur_stairs                 = 203,
        tile_204                      = 204,
        tile_205                      = 205,
        end_bricks                    = 206,
        frosted_ice                   = 207,
        end_rod                       = 208,
        end_gateway                   = 209,
        tile_210                      = 210,
        tile_211                      = 211,
        tile_212                      = 212,
        magma                         = 213,
        nether_wart_block             = 214,
        red_nether_brick              = 215,
        bone_block                    = 216,
        tile_217                      = 217,
        shulker_box                   = 218,
        glazedTerracotta_purple       = 219,
        glazedTerracotta_white        = 220,
        glazedTerracotta_orange       = 221,
        glazedTerracotta_magenta      = 222,
        glazedTerracotta_light_blue   = 223,
        glazedTerracotta_yellow       = 224,
        glazedTerracotta_lime         = 225,
        glazedTerracotta_pink         = 226,
        glazedTerracotta_gray         = 227,
        glazedTerracotta_silver       = 228,
        glazedTerracotta_cyan         = 229,
        tile_230                      = 230,
        glazedTerracotta_blue         = 231,
        glazedTerracotta_brown        = 232,
        glazedTerracotta_green        = 233,
        glazedTerracotta_red          = 234,
        glazedTerracotta_black        = 235,
        concrete                      = 236,
        concrete_powder               = 237,
        tile_238                      = 238,
        tile_239                      = 239,
        chorus_plant                  = 240,
        stained_glass                 = 241,
        tile_242                      = 242,
        podzol                        = 243,
        tile_beetroot                 = 244,
        stonecutter                   = 245,
        glowingobsidian               = 246,
        netherreactor                 = 247,
        info_update                   = 248,
        info_update2                  = 249,
        movingBlock                   = 250,
        observer                      = 251,
        structure_block               = 252,
        tile_253                      = 253,
        tile_254                      = 254,
        reserved6                     = 255,
    };

    template <typename T>
    struct TypeWrap
    {
        template <typename>
        friend struct TypeWrap;

        T value;

        TypeWrap() {}

        explicit TypeWrap(const T &v) :
            value(v) {}

        TypeWrap(const TypeWrap &other) :
            value(other.value) {}

        TypeWrap(TypeWrap &&other) :
            value(std::move(other.value)) {}

        template <typename U, typename = std::enable_if_t<std::is_convertible_v<U *, T *>>>
        TypeWrap(TypeWrap<U> &&other) :
            value(std::move(other.value)) {}

        operator T &()
        {
            return value;
        }

        operator const T &() const
        {
            return value;
        }

        TypeWrap &operator=(const TypeWrap &rhs)
        {
            this->value = rhs.value;
            return *this;
        }

        bool operator==(const TypeWrap &rhs) const
        {
            return value == rhs.value;
        }

        bool operator<(const TypeWrap &rhs) const
        {
            return value < rhs.value;
        }
    };

    struct BlockID : public TypeWrap<u8>
    {
        static inline BlockID &AIR = *(BlockID *)0xA34724;

        // FUN_0x629924
        BlockID() {}

        BlockID(u8 v) :
            TypeWrap(v) {}
    };

    struct Brightness : public TypeWrap<u8>
    {
        Brightness() {}

        Brightness(u8 v) :
            TypeWrap(v) {}
    };

    class BlockData
    {
    public:
        static inline BlockData &AIR = *(BlockData *)0xA34729;

        BlockID id;
        DataID  data;

        BlockData() :
            id(0), data(0) {};

        explicit BlockData(BlockID id) :
            id(id), data(0) {}

        BlockData(BlockID id, DataID data) :
            id(id), data(data) {}

        BlockData(const BlockData &other) :
            id(other.id), data(other.data) {}

        bool operator==(const BlockData &rhs) const
        {
            return (this->id == rhs.id) && (this->data == rhs.data);
        }

    private:
    };
}    // namespace MC3DSPluginFramework