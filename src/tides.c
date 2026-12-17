#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "event_object_movement.h"
#include "metatile_behavior.h"
#include "moon.h"
#include "overworld.h"
#include "rtc.h"
#include "string_util.h"
#include "tides.h"
#include "trig.h"
#include "config/tides.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"

// Core #27 / Scenes rows 87-88: tides.
// A beach's normal map is HIGH tide. At low tide the sand grows by 1 or 2 rows into the sea. Which tiles change, and to what,
// is worked out when the ROM is built (tools/tides/gen_tide_tiles.py); this file only picks the tide and copies those tiles
// in, both on the beach's own map and where the beach shows at the edge of a connected map.
// All timing numbers are in include/config/tides.h. Beaches are listed in src/data/tide_beaches.json.

struct TideTile
{
    u8 x, y;
    u16 blocks[TIDE_MAX_ROWS + 1]; // by exposed rows; 0 = the normal map
};

struct TideBeach
{
    u16 map;
    u16 count;
    const struct TideTile *tiles;
};

#include "data/tide_tiles.h"

#define TIDE_ELEVATION_SAND 3

static const u16 sRowDepths[TIDE_MAX_ROWS] = TIDE_ROW_DEPTHS;

EWRAM_DATA static u8 sRows = 0;             // rows currently drawn
EWRAM_DATA static u8 sDebugMode = TIDE_DEBUG_OFF;
EWRAM_DATA static bool8 sBeachNearby = FALSE; // the current map or a connected one has a beach
EWRAM_DATA static bool8 sNeedsRedraw = FALSE;
EWRAM_DATA static bool8 sHolding = FALSE;   // the drawn tide waits for the player to step off (see GetRowsForPlayer)
EWRAM_DATA static u8 sTimer = 0;

static const struct TideBeach *GetBeach(u32 mapGroup, u32 mapNum)
{
    u32 i, map = (mapGroup << 8) | mapNum;

    for (i = 0; i < ARRAY_COUNT(sTideBeaches); i++)
    {
        if (sTideBeaches[i].map == map)
            return &sTideBeaches[i];
    }
    return NULL;
}

static const struct TideBeach *GetCurrentBeach(void)
{
    return GetBeach(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
}

// NULL = the tide doesn't change this tile of the current map.
static const struct TideTile *GetTideTile(s32 x, s32 y)
{
    u32 i;
    const struct TideBeach *beach = GetCurrentBeach();

    if (beach == NULL)
        return NULL;
    for (i = 0; i < beach->count; i++)
    {
        if (beach->tiles[i].x == x && beach->tiles[i].y == y)
            return &beach->tiles[i];
    }
    return NULL;
}

static bool32 IsSand(const struct TideTile *tile, u32 rows)
{
    return UNPACK_ELEVATION(tile->blocks[rows]) == TIDE_ELEVATION_SAND;
}

// ---------------------------------------------------------------- Timing

// Minutes (in hundredths) since a known high tide. Same clock as the moon: the console's real date.
static u32 GetTideClock(void)
{
    struct SiiRtcInfo rtc;
    u32 minutes;

    RtcGetInfo(&rtc);
    minutes = (RtcGetDayCount(&rtc) - 1) * (HOURS_PER_DAY * MINUTES_PER_HOUR) + ConvertBcdToBinary(rtc.hour) * MINUTES_PER_HOUR + ConvertBcdToBinary(rtc.minute);
    if (minutes < TIDE_REFERENCE_MINUTES)
        return 0;
    return ((minutes - TIDE_REFERENCE_MINUTES) * 100) % TIDE_PERIOD_X100;
}

// How far the sea swings from its middle level today: TIDE_RANGE_SPRING at new and full moon, TIDE_RANGE_NEAP at the quarters.
static s32 GetTideRange(void)
{
    u32 angle = (GetMoonAge() * 512 / SYNODIC_MONTH_HOURS_X100) % 256; // two cycles per month

    return (TIDE_RANGE_SPRING + TIDE_RANGE_NEAP) / 2 + Cos(angle, (TIDE_RANGE_SPRING - TIDE_RANGE_NEAP) / 2);
}

// Sea level now, compared to the middle: positive = high.
static s32 GetTideHeight(void)
{
    return Cos(GetTideClock() * 256 / TIDE_PERIOD_X100, GetTideRange());
}

static u32 GetTideRows(void)
{
    s32 height;
    u32 rows;

    switch (sDebugMode)
    {
    case TIDE_DEBUG_HIGH:
        return 0;
    case TIDE_DEBUG_LOW_NEAP:
        return 1;
    case TIDE_DEBUG_LOW_SPRING:
        return TIDE_MAX_ROWS;
    }

    height = GetTideHeight();
    for (rows = 0; rows < TIDE_MAX_ROWS && height <= -(s32)sRowDepths[rows]; rows++)
        ;
    return rows;
}

// ---------------------------------------------------------------- Drawing

// The tide to draw now. Never strands the player: while the real tide would put a walking player's tile under water (or a
// surfing player's on land), the beach keeps the nearest tide that suits them until they step off.
static u32 GetRowsForPlayer(bool32 surfing)
{
    const struct TideTile *tile = GetTideTile(gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y);
    u32 rows = GetTideRows();

    sHolding = FALSE;
    if (tile == NULL || (surfing && !IsSand(tile, rows)) || (!surfing && IsSand(tile, rows)))
        return rows;
    sHolding = TRUE;
    if (surfing)
    {
        while (rows > 0 && IsSand(tile, rows))
            rows--;
    }
    else
    {
        while (rows < TIDE_MAX_ROWS && !IsSand(tile, rows))
            rows++;
    }
    return rows;
}

// (left, top) is where the beach's map starts, in the current map's coordinates. Tiles outside the loaded area are skipped.
static void DrawBeach(const struct TideBeach *beach, s32 left, s32 top)
{
    u32 i;

    for (i = 0; i < beach->count; i++)
    {
        const struct TideTile *tile = &beach->tiles[i];
        MapGridSetMetatileEntryAt(left + tile->x + MAP_OFFSET, top + tile->y + MAP_OFFSET, tile->blocks[sRows]);
    }
}

static void DrawBeaches(void)
{
    s32 i;
    const struct MapConnections *connections = gMapHeader.connections;
    const struct TideBeach *beach = GetCurrentBeach();

    sBeachNearby = FALSE;
    if (beach != NULL)
    {
        DrawBeach(beach, 0, 0);
        sBeachNearby = TRUE;
    }
    if (connections == NULL)
        return;
    for (i = 0; i < connections->count; i++)
    {
        const struct MapConnection *connection = &connections->connections[i];
        const struct MapLayout *layout;

        beach = GetBeach(connection->mapGroup, connection->mapNum);
        if (beach == NULL)
            continue;
        sBeachNearby = TRUE;
        layout = GetMapHeaderFromConnection(connection)->mapLayout;
        switch (connection->direction)
        {
        case CONNECTION_SOUTH:
            DrawBeach(beach, connection->offset, gMapHeader.mapLayout->height);
            break;
        case CONNECTION_NORTH:
            DrawBeach(beach, connection->offset, -layout->height);
            break;
        case CONNECTION_WEST:
            DrawBeach(beach, -layout->width, connection->offset);
            break;
        case CONNECTION_EAST:
            DrawBeach(beach, gMapHeader.mapLayout->width, connection->offset);
            break;
        }
    }
}

// ---------------------------------------------------------------- Hooks

// Called when a map's tiles are loaded (src/fieldmap.c).
void Tides_OnMapLoad(bool32 fromSave)
{
    bool32 surfing;
    u32 rows;

    // Continuing a save: the player's state isn't loaded yet, but the saved map around them shows what they stood on.
    if (fromSave)
        surfing = MapGridGetMetatileBehaviorAt(gSaveBlock1Ptr->pos.x + MAP_OFFSET, gSaveBlock1Ptr->pos.y + MAP_OFFSET) == MB_OCEAN_WATER;
    else
        surfing = TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) != 0;
    rows = GetRowsForPlayer(surfing);
    // Walking in from a connected map keeps what's already on screen, which may show an older tide.
    sNeedsRedraw = (rows != sRows);
    sRows = rows;
    DrawBeaches();
}

// Called every overworld frame while the player has control (src/overworld.c).
void Tides_Update(void)
{
    if (!sBeachNearby || gPlayerAvatar.tileTransitionState == T_TILE_TRANSITION)
        return;
    if (sHolding || ++sTimer % TIDE_CHECK_FRAMES == 0)
    {
        u32 rows = GetRowsForPlayer(TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) != 0);
        if (rows != sRows)
        {
            sRows = rows;
            sNeedsRedraw = TRUE;
        }
    }
    if (sNeedsRedraw)
    {
        DrawBeaches();
        DrawWholeMapView();
        sNeedsRedraw = FALSE;
    }
}

// The player stands on sand that is sea at high tide: the TIDE FLATS encounter area.
bool32 Tides_IsPlayerOnFlats(void)
{
    const struct TideTile *tile = GetTideTile(gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y);

    return tile != NULL && !IsSand(tile, 0) && IsSand(tile, sRows);
}

// A tile of the current map that a lower tide uncovers, but not this one. Items buried there can't be found yet.
bool32 Tides_IsUnderWater(s32 x, s32 y)
{
    const struct TideTile *tile = GetTideTile(x, y);

    return tile != NULL && IsSand(tile, TIDE_MAX_ROWS) && !IsSand(tile, sRows);
}

// ---------------------------------------------------------------- Debug (Time menu)

void Tides_SetDebugMode(u32 mode)
{
    sDebugMode = mode;
    sTimer = TIDE_CHECK_FRAMES - 1; // check right away
}

// Debug "Show tide": STR_VAR_1 = exposed rows, STR_VAR_2 = time to the next high tide, STR_VAR_3 = today's strength.
// Returns the debug mode.
u16 Tides_BufferDebugInfo(void)
{
    u32 minutes = (TIDE_PERIOD_X100 - GetTideClock()) / 100;
    u8 *str;

    ConvertIntToDecimalStringN(gStringVar1, GetTideRows(), STR_CONV_MODE_LEFT_ALIGN, 1);
    str = ConvertIntToDecimalStringN(gStringVar2, minutes / MINUTES_PER_HOUR, STR_CONV_MODE_LEFT_ALIGN, 2);
    str = StringCopy(str, COMPOUND_STRING("h "));
    str = ConvertIntToDecimalStringN(str, minutes % MINUTES_PER_HOUR, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopy(str, COMPOUND_STRING("m"));
    ConvertIntToDecimalStringN(gStringVar3, GetTideRange() * 100 / TIDE_RANGE_SPRING, STR_CONV_MODE_LEFT_ALIGN, 3);
    return sDebugMode;
}
