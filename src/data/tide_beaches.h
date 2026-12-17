// Beaches with tides (src/tides.c). To add one: a line here with the part of the map whose shoreline moves, and a line
// in src/data/wild_encounter_areas.h with .tideFlats = TRUE for what lives on the exposed sand.
// The beach must use the shoreline tiles of gTileset_General (below). Leave the rectangle's edge short of docks and stairs.

static const struct TideBeach sTideBeaches[] =
{
    { MAP_ROUTE104, 8, 55, 30, 78, .wetMetatiles = 0x3B8 }, // the SOUTH beach, from just below the dock
};

// Rocks in the sea (gTileset_General).
static const struct { u16 first, last; } sSeaRockMetatiles[] =
{
    { 0x150, 0x153 },
    { 0x158, 0x159 },
    { 0x172, 0x176 },
    { 0x17B, 0x17E },
    { 0x182, 0x184 },
};

// Wet (darker) versions of the beach, 25 in a row starting at .wetMetatiles in the map's secondary tileset. They are the
// same tiles drawn with a darker sand palette (gTileset_Rustboro: palette 7, colors 11-14). 0 = the uncovered sand looks dry.
#define WET_SHORE      0  // sWetShoreMetatiles, the sea's edge next to wet sand
#define WET_SAND       9  // sWetSandMetatiles
#define WET_DRY_EDGE   13 // sWetShoreMetatiles again: the high-tide line, dry sand's edge on wet sand
#define WET_DRY_N_EDGE 22 // sWetSandMetatiles without the first: the high-tide line on a north shore

// gTileset_General's beach. The shoreline is drawn on the sea tiles, except to the north, where it's on the sand.
// "LAND_E" = the sand is to the east of this sea tile.
#define METATILE_TIDE_WATER            0x170
#define METATILE_TIDE_WATER_LAND_E_TOP 0x11B
#define METATILE_TIDE_WATER_LAND_E     0x123
#define METATILE_TIDE_WATER_LAND_NE    0x12B
#define METATILE_TIDE_WATER_LAND_N     0x12C
#define METATILE_TIDE_WATER_LAND_NW    0x12D
#define METATILE_TIDE_WATER_LAND_W     0x125
#define METATILE_TIDE_WATER_LAND_W_TOP 0x11D
#define METATILE_TIDE_WATER_LAND_N_E   0x145
#define METATILE_TIDE_WATER_LAND_N_W   0x146
#define METATILE_TIDE_SAND             0x124
#define METATILE_TIDE_SAND_N_EDGE      0x11C
#define METATILE_TIDE_SAND_NW_CORNER   0x13D
#define METATILE_TIDE_SAND_NE_CORNER   0x13E

#define TIDE_ELEVATION_WATER 1
#define TIDE_ELEVATION_SAND  3

static const u16 sWetShoreMetatiles[] =
{
    METATILE_TIDE_WATER_LAND_E_TOP, METATILE_TIDE_WATER_LAND_E, METATILE_TIDE_WATER_LAND_NE,
    METATILE_TIDE_WATER_LAND_N, METATILE_TIDE_WATER_LAND_NW, METATILE_TIDE_WATER_LAND_W,
    METATILE_TIDE_WATER_LAND_W_TOP, METATILE_TIDE_WATER_LAND_N_E, METATILE_TIDE_WATER_LAND_N_W,
};

static const u16 sWetSandMetatiles[] =
{
    METATILE_TIDE_SAND, METATILE_TIDE_SAND_N_EDGE, METATILE_TIDE_SAND_NW_CORNER, METATILE_TIDE_SAND_NE_CORNER,
};
