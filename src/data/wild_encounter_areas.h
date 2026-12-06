// BestRomHackEver Feature Plan Core #59: encounter areas within a map.
// A map can have several grass tables, each tied to a rectangle of tiles (inclusive map coordinates). Standing in
// an area uses its table; tiles outside every area use the map's normal table from gWildMonHeaders. Surfing,
// fishing, rock smash and headbutt always use the map's normal tables.
// The tables themselves live in src/data/wild_encounters.json, group "gWildMonAreaHeaders" (base_label X gives
// X_LandMonsInfo; a base_label ending in _Night gives the night table). First match wins if areas overlap.
// To add one: add the table to that JSON group, then a line here.
//
// .landNight is optional: NULL = .land at every time of day.

static const struct WildEncounterArea sWildEncounterAreas[] =
{
    // ROUTE 104 SOUTH: from PETALBURG up to the WOODS' south entrances (rows 38 and 42). Encounters rows 68-79.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 0, 35, 39, 79, &gRoute104_South_LandMonsInfo, NULL },
    // ROUTE 104 NORTH: from the WOODS' north exit (row 30) up to RUSTBORO. Encounters rows 2043-2054.
    { MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), 0, 0, 39, 34, &gRoute104_North_LandMonsInfo, NULL },
};
