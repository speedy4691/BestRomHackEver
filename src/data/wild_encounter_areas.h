// BestRomHackEver Feature Plan Core #59: encounter areas within a map.
// A map can have several grass and fishing tables, each tied to a rectangle of tiles (inclusive map coordinates).
// Grass uses the tile the player stands on; fishing uses the water tile being fished (the one in front of the
// player). A tile outside every area with that kind of table uses the map's normal table from gWildMonHeaders.
// Surfing, rock smash and headbutt always use the map's normal tables.
// The tables themselves live in src/data/wild_encounters.json, group "gWildMonAreaHeaders" (base_label X gives
// X_LandMonsInfo / X_FishingMonsInfo; a base_label ending in _Night gives the night table). First match wins if
// areas overlap, among the areas that have a table of that kind.
// To add one: add the table to that JSON group, then a line here.
//
// .landNight is optional: NULL = .land at every time of day. NULL .land or .fishing = this area doesn't change it.

static const struct WildEncounterArea sWildEncounterAreas[] =
{
    // TIDE FLATS on ROUTE 104's SOUTH beach: only the sand uncovered at low tide. Encounters rows 2086-2097. Before ROUTE 104 SOUTH.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 8, 55, 30, 78, &gRoute104_TideFlats_LandMonsInfo, NULL, NULL, .tideFlats = TRUE },
    // TIDE FLATS on ROUTE 115's beach by RUSTBORO: the same POKéMON and rates, Lv 12-14 (Scenes row 88).
    { MAP_GROUP(MAP_ROUTE115), MAP_NUM(MAP_ROUTE115), 2, 58, 20, 77, &gRoute115_TideFlats_LandMonsInfo, NULL, NULL, .tideFlats = TRUE },
    // ROUTE 104 SOUTH: from PETALBURG up to the WOODS' south entrances (rows 38 and 42). Encounters rows 68-79.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 0, 35, 39, 79, &gRoute104_South_LandMonsInfo, NULL, NULL },
    // DRAGON GRASS (Scenes RUSTBORO dragon patch): the tall grass at x 10-15, y 0-6 behind the DRAGON GATE (x 16), around
    // the DRAGON POOL. Encounters rows 2061-2084 (BAGON by day, DRATINI at night). Must come before ROUTE 104 NORTH.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 10, 0, 15, 6, &gRoute104_DragonGrass_LandMonsInfo, &gRoute104_DragonGrass_Night_LandMonsInfo, NULL },
    // DRAGON POOL: the 2x2 pool in the middle of the dragon grass (x 12-13, y 2-3). Encounters row 2085: every SUPER
    // ROD slot is HORSEA. A table covers every rod, so the OLD and GOOD ROD slots copy ROUTE 104's normal table.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 12, 2, 13, 3, NULL, NULL, &gRoute104_DragonPool_FishingMonsInfo },
    // ROUTE 104 NORTH: from the WOODS' north exit (row 30) up to RUSTBORO. Encounters rows 2043-2054.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 0, 0, 39, 34, &gRoute104_North_LandMonsInfo, NULL, NULL },
    // FLOWER SHOP POOL: the small pool behind the PRETTY PETAL flower shop (water tiles x 4-6, y 6-7).
    // Encounters rows 2055-2060. The rest of ROUTE 104 keeps the map's normal fishing table.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 4, 6, 6, 7, NULL, NULL, &gRoute104_FlowerShopPool_FishingMonsInfo },
};
