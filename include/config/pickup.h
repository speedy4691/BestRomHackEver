#ifndef GUARD_CONFIG_PICKUP_H
#define GUARD_CONFIG_PICKUP_H

// BestRomHackEver: all Pickup numbers in one place (src/treasure_pickup.c, Pickup_OnStep).
// Pickup works by steps, not after battles. Every N steps, each party POKéMON with Pickup that isn't holding
// anything gets one roll. Eggs never pick up. The Battle Pyramid keeps the vanilla after-battle rule.

// Core #47: normal Pickup (every POKéMON except the treasure ZIGZAGOON) finds its usual level-based items.
// Average: 1 item per (interval * 100 / chance) steps = 2,000 steps.
#define PICKUP_BY_STEPS        TRUE // FALSE = vanilla (10% after each battle).
#define PICKUP_STEP_INTERVAL   20   // Steps between rolls.
#define PICKUP_STEP_CHANCE     1    // Percent per roll.

// Core #42 / #66: the treasure ZIGZAGOON from the PETALBURG GYM aide (the COMPANION). Always by steps, and what it
// finds goes straight to the BAG. Every TREASURE_PICKUP_STEP_INTERVAL steps it makes TWO separate rolls:
// - TYPE-BOOSTING items (the lists below; which one depends on the weather first, then the map; anywhere not
//   listed: no roll). Average: 1 per (interval * 1000 / chance) = 5,000 steps running, 2,500 walking (playtest 2026-12-04 #2: was 1%,
//   cut by 5; future aides sell upgrades).
// - GENERAL items: anywhere, one roll on the vanilla Pickup table for its level (like normal Pickup).
//   Average: 1 per 2,000 steps running, 1 per 1,000 walking (Core #66, V17).
// If both roll on the same check, it finds the type-boosting item.
#define TREASURE_PICKUP_STEP_INTERVAL     10 // Steps between rolls.
// V17: the two chances below are for running. Each step WALKED since the last roll counts this many times, so 10
// walked steps double the chance and 5 walked + 5 run give 1.5x. Surfing counts as running; nothing on a bike.
#define TREASURE_PICKUP_WALK_MULTIPLIER   2
#define TREASURE_PICKUP_CHANCE_PERMILLE   2  // Type-boosting chance per roll, in tenths of a percent (2 = 0.2%).
#define TREASURE_PICKUP_GENERAL_PERMILLE  5  // General-item chance per roll, in tenths of a percent (5 = 0.5%; V14, was 1%).

// Weather overrides the map (the current overworld weather).
#define TREASURE_PICKUP_WEATHER_ITEMS                        \
    TREASURE_WEATHER(WEATHER_RAIN,              ITEM_MYSTIC_WATER)   \
    TREASURE_WEATHER(WEATHER_DOWNPOUR,          ITEM_MYSTIC_WATER)   \
    TREASURE_WEATHER(WEATHER_RAIN_THUNDERSTORM, ITEM_MAGNET)         \
    TREASURE_WEATHER(WEATHER_DROUGHT,           ITEM_CHARCOAL)       \
    TREASURE_WEATHER(WEATHER_SANDSTORM,         ITEM_SOFT_SAND)      \
    TREASURE_WEATHER(WEATHER_SNOW,              ITEM_NEVER_MELT_ICE) \
    TREASURE_WEATHER(WEATHER_FOG_HORIZONTAL,    ITEM_SPELL_TAG)      \
    TREASURE_WEATHER(WEATHER_FOG_DIAGONAL,      ITEM_SPELL_TAG)

// Item by map. ROUTE 104 is split: south of PETALBURG WOODS (y >= TREASURE_ROUTE104_SOUTH_MIN_Y) finds SOFT SAND,
// the north part finds nothing (weather only).
#define TREASURE_PICKUP_MAP_ITEMS                         \
    TREASURE_MAP(MAP_ROUTE101,       ITEM_SILK_SCARF)     \
    TREASURE_MAP(MAP_ROUTE102,       ITEM_MIRACLE_SEED)   \
    TREASURE_MAP(MAP_ROUTE103,       ITEM_SHARP_BEAK)     \
    TREASURE_MAP(MAP_PETALBURG_WOODS, ITEM_SILVER_POWDER)

#define TREASURE_ROUTE104_SOUTH_MIN_Y 39
#define TREASURE_ROUTE104_SOUTH_ITEM  ITEM_SOFT_SAND

#endif // GUARD_CONFIG_PICKUP_H
