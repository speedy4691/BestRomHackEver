#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "event_object_movement.h"
#include "metatile_behavior.h"
#include "moon.h"
#include "rtc.h"
#include "string_util.h"
#include "tides.h"
#include "trig.h"
#include "config/tides.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"

// Core #27 / Scenes row 87: tides.
// A beach's normal map is HIGH tide. At low tide the sand grows by 1 or 2 rows into the sea. Nothing is stored per tile:
// every tile of the beach is worked out from the normal map plus the number of exposed rows, so a new beach only needs
// a rectangle in src/data/tide_beaches.h (and a table in wild_encounter_areas.h).
// All timing numbers are in include/config/tides.h.

struct TideBeach
{
    u16 map;
    u8 left, top, right, bottom; // inclusive map coordinates
    u16 wetMetatiles; // see src/data/tide_beaches.h
};

#include "data/tide_beaches.h"

#define HOLD_RADIUS TIDE_MAX_ROWS
#define HOLD_SIZE   (HOLD_RADIUS * 2 + 1)
#define HOLD_BIT(dx, dy) (1u << (((dy) + HOLD_RADIUS) * HOLD_SIZE + (dx) + HOLD_RADIUS))
STATIC_ASSERT(HOLD_SIZE * HOLD_SIZE <= 32, TideHoldFitsInU32);

static const u16 sRowDepths[TIDE_MAX_ROWS] = TIDE_ROW_DEPTHS;

EWRAM_DATA static u8 sRows = 0;             // rows currently drawn
EWRAM_DATA static u8 sDebugMode = TIDE_DEBUG_OFF;
EWRAM_DATA static bool8 sHolding = FALSE;   // a tile is being kept for the player (see HoldForPlayer)
EWRAM_DATA static bool8 sNeedsRedraw = FALSE;
EWRAM_DATA static u8 sTimer = 0;
EWRAM_DATA static s16 sHoldX = 0;
EWRAM_DATA static s16 sHoldY = 0;
EWRAM_DATA static u32 sHoldSand = 0;        // tiles around (sHoldX, sHoldY) that stay sand; 0 = none

static const struct TideBeach *GetCurrentBeach(void)
{
    u32 i, map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sTideBeaches); i++)
    {
        if (sTideBeaches[i].map == map)
            return &sTideBeaches[i];
    }
    return NULL;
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

// ---------------------------------------------------------------- Which tiles are land

static u32 GetBaseMetatile(s32 x, s32 y)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;

    if (x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return METATILE_TIDE_WATER;
    return layout->map[y * layout->width + x] & MAPGRID_METATILE_ID_MASK;
}

static u32 GetBaseBehavior(s32 x, s32 y)
{
    return GetAttributeByMetatileIdAndMapLayout(GetBaseMetatile(x, y), METATILE_ATTRIBUTE_BEHAVIOR, gMapHeader.mapLayout->isFrlg);
}

static bool32 IsBaseWater(s32 x, s32 y)
{
    return GetBaseBehavior(x, y) == MB_OCEAN_WATER;
}

// Rocks standing in the sea count as sea. The sand never reaches them.
static bool32 IsSeaRock(s32 x, s32 y)
{
    u32 i, metatile = GetBaseMetatile(x, y);

    for (i = 0; i < ARRAY_COUNT(sSeaRockMetatiles); i++)
    {
        if (metatile >= sSeaRockMetatiles[i].first && metatile <= sSeaRockMetatiles[i].last)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsInBeach(const struct TideBeach *beach, s32 x, s32 y)
{
    return x >= beach->left && x <= beach->right && y >= beach->top && y <= beach->bottom;
}

// A sea tile that is sand when `rows` rows are exposed.
static bool32 IsExposed(const struct TideBeach *beach, s32 x, s32 y, s32 rows)
{
    s32 dx, dy;

    if (rows == 0 || !IsInBeach(beach, x, y) || !IsBaseWater(x, y))
        return FALSE;
    if (IsSeaRock(x - 1, y) || IsSeaRock(x + 1, y) || IsSeaRock(x, y - 1) || IsSeaRock(x, y + 1))
        return FALSE;
    for (dy = -rows; dy <= rows; dy++)
    {
        for (dx = -rows; dx <= rows; dx++)
        {
            if (GetBaseBehavior(x + dx, y + dy) == MB_SAND)
                return TRUE;
        }
    }
    return FALSE;
}

static bool32 IsHeldSand(s32 x, s32 y)
{
    s32 dx = x - sHoldX, dy = y - sHoldY;

    return sHoldSand != 0 && abs(dx) <= HOLD_RADIUS && abs(dy) <= HOLD_RADIUS && (sHoldSand & HOLD_BIT(dx, dy));
}

static bool32 IsLand(const struct TideBeach *beach, s32 x, s32 y)
{
    if (IsBaseWater(x, y))
        return IsHeldSand(x, y) || IsExposed(beach, x, y, sRows);
    return !IsSeaRock(x, y);
}

// The shoreline tile for (x, y), from the tiles around it. With 0 rows this gives back the normal map exactly.
static u32 GetShoreMetatile(const struct TideBeach *beach, s32 x, s32 y, bool32 land)
{
    bool32 north = IsLand(beach, x, y - 1);
    bool32 northEast = IsLand(beach, x + 1, y - 1);
    bool32 northWest = IsLand(beach, x - 1, y - 1);

    if (land)
    {
        if (north)
            return METATILE_TIDE_SAND;
        if (northEast)
            return METATILE_TIDE_SAND_NW_CORNER;
        return northWest ? METATILE_TIDE_SAND_NE_CORNER : METATILE_TIDE_SAND_N_EDGE;
    }
    if (IsLand(beach, x + 1, y))
    {
        if (north)
            return METATILE_TIDE_WATER_LAND_N_E;
        return northEast ? METATILE_TIDE_WATER_LAND_E : METATILE_TIDE_WATER_LAND_E_TOP;
    }
    if (IsLand(beach, x - 1, y))
    {
        if (north)
            return METATILE_TIDE_WATER_LAND_N_W;
        return northWest ? METATILE_TIDE_WATER_LAND_W : METATILE_TIDE_WATER_LAND_W_TOP;
    }
    if (north)
        return METATILE_TIDE_WATER_LAND_N;
    if (northEast)
        return METATILE_TIDE_WATER_LAND_NE;
    return northWest ? METATILE_TIDE_WATER_LAND_NW : METATILE_TIDE_WATER;
}

static bool32 IsUncovered(const struct TideBeach *beach, s32 x, s32 y)
{
    return IsBaseWater(x, y) && IsLand(beach, x, y);
}

static s32 FindMetatile(const u16 *list, u32 count, u32 metatile)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (list[i] == metatile)
            return i;
    }
    return -1;
}

// Swaps a shoreline tile for its wet version where the tide uncovered the sand.
static u32 GetWetMetatile(const struct TideBeach *beach, s32 x, s32 y, bool32 land, u32 shore)
{
    u32 base = GetBaseMetatile(x, y);
    s32 i, dx, dy;

    if (!land)
    {
        i = FindMetatile(sWetShoreMetatiles, ARRAY_COUNT(sWetShoreMetatiles), shore);
        if (i < 0)
            return shore;
        for (dy = -1; dy <= 1; dy++)
        {
            for (dx = -1; dx <= 1; dx++)
            {
                if (IsUncovered(beach, x + dx, y + dy))
                    return beach->wetMetatiles + WET_SHORE + i;
            }
        }
        return shore;
    }
    if (IsBaseWater(x, y))
    {
        i = FindMetatile(sWetShoreMetatiles, ARRAY_COUNT(sWetShoreMetatiles), base);
        if (shore == METATILE_TIDE_SAND && i >= 0)
            return beach->wetMetatiles + WET_DRY_EDGE + i;
        return beach->wetMetatiles + WET_SAND + FindMetatile(sWetSandMetatiles, ARRAY_COUNT(sWetSandMetatiles), shore);
    }
    i = FindMetatile(sWetSandMetatiles, ARRAY_COUNT(sWetSandMetatiles), base);
    if (shore == METATILE_TIDE_SAND && i > 0)
        return beach->wetMetatiles + WET_DRY_N_EDGE + i - 1;
    return shore;
}

// ---------------------------------------------------------------- Never strand the player

// The tide came in around a player standing on exposed sand: their tile and the shortest way back to dry sand stay sand.
static void HoldPathForPlayer(const struct TideBeach *beach, s32 px, s32 py)
{
    static const s8 sSteps[][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
    u8 queue[HOLD_SIZE * HOLD_SIZE];
    u8 from[HOLD_SIZE * HOLD_SIZE];
    u32 head = 0, tail = 0, i, seen;
    s32 x, y, dx, dy;

    seen = HOLD_BIT(0, 0);
    queue[tail++] = HOLD_RADIUS * HOLD_SIZE + HOLD_RADIUS;
    while (head < tail)
    {
        u32 cell = queue[head++];
        dx = (s32)(cell % HOLD_SIZE) - HOLD_RADIUS;
        dy = (s32)(cell / HOLD_SIZE) - HOLD_RADIUS;
        x = px + dx;
        y = py + dy;

        if (GetBaseBehavior(x, y) == MB_SAND || IsExposed(beach, x, y, sRows))
        {
            // Dry sand: hold every tile on the way back to the player.
            sHoldSand = HOLD_BIT(0, 0);
            while (cell != HOLD_RADIUS * HOLD_SIZE + HOLD_RADIUS)
            {
                sHoldSand |= 1u << cell;
                cell = from[cell];
            }
            break;
        }
        for (i = 0; i < ARRAY_COUNT(sSteps); i++)
        {
            s32 nx = dx + sSteps[i][0], ny = dy + sSteps[i][1];
            if (abs(nx) > HOLD_RADIUS || abs(ny) > HOLD_RADIUS || (seen & HOLD_BIT(nx, ny)))
                continue;
            if (GetBaseBehavior(px + nx, py + ny) != MB_SAND && !IsExposed(beach, px + nx, py + ny, TIDE_MAX_ROWS))
                continue;
            seen |= HOLD_BIT(nx, ny);
            from[(ny + HOLD_RADIUS) * HOLD_SIZE + nx + HOLD_RADIUS] = cell;
            queue[tail++] = (ny + HOLD_RADIUS) * HOLD_SIZE + nx + HOLD_RADIUS;
        }
    }
    if (sHoldSand == 0)
        sHoldSand = HOLD_BIT(0, 0);
}

static void ApplyTide(const struct TideBeach *beach, bool32 surfing, bool32 wetSand)
{
    s32 x, y;
    s32 px = gSaveBlock1Ptr->pos.x, py = gSaveBlock1Ptr->pos.y;
    bool32 keepWater = FALSE;

    sRows = GetTideRows();
    sHoldX = px;
    sHoldY = py;
    sHoldSand = 0;
    if (IsInBeach(beach, px, py) && IsBaseWater(px, py))
    {
        if (surfing)
            keepWater = IsExposed(beach, px, py, sRows); // the tide went out under a surfing player: same idea, the other way
        else if (!IsExposed(beach, px, py, sRows) && IsExposed(beach, px, py, TIDE_MAX_ROWS))
            HoldPathForPlayer(beach, px, py);
    }
    sHolding = keepWater || sHoldSand != 0;

    for (y = beach->top; y <= beach->bottom; y++)
    {
        for (x = beach->left; x <= beach->right; x++)
        {
            bool32 land;
            u32 entry;

            if (!IsBaseWater(x, y) && GetBaseBehavior(x, y) != MB_SAND)
                continue;
            land = IsLand(beach, x, y);
            if (keepWater && x == px && y == py)
                entry = METATILE_TIDE_WATER | (TIDE_ELEVATION_WATER << MAPGRID_ELEVATION_SHIFT);
            else
            {
                entry = GetShoreMetatile(beach, x, y, land);
                if (wetSand && beach->wetMetatiles != 0)
                    entry = GetWetMetatile(beach, x, y, land, entry);
                entry |= (land ? TIDE_ELEVATION_SAND : TIDE_ELEVATION_WATER) << MAPGRID_ELEVATION_SHIFT;
            }
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, entry);
        }
    }
}

// ---------------------------------------------------------------- Hooks

// Called when a map's tiles are loaded (src/fieldmap.c).
void Tides_OnMapLoad(bool32 fromSave)
{
    const struct TideBeach *beach = GetCurrentBeach();
    bool32 surfing;

    sHolding = FALSE;
    sNeedsRedraw = FALSE;
    if (beach == NULL)
        return;
    // Continuing a save: the player's state isn't loaded yet, but the saved map around them shows what they stood on.
    if (fromSave)
        surfing = MapGridGetMetatileBehaviorAt(gSaveBlock1Ptr->pos.x + MAP_OFFSET, gSaveBlock1Ptr->pos.y + MAP_OFFSET) == MB_OCEAN_WATER;
    else
        surfing = TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) != 0;
    ApplyTide(beach, surfing, TRUE);
    sNeedsRedraw = TRUE; // walking in from a connected map doesn't redraw what's already on screen
}

// Called right before walking or surfing into a connected map (src/fieldmap.c). What's on screen stays, but is drawn with
// the next map's secondary tileset, so the wet tiles go back to normal sand first.
void Tides_BeforeMapTransition(void)
{
    const struct TideBeach *beach = GetCurrentBeach();

    if (beach == NULL || beach->wetMetatiles == 0 || (sRows == 0 && !sHolding))
        return;
    ApplyTide(beach, TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) != 0, FALSE);
    DrawWholeMapView();
}

// Called every overworld frame while the player has control (src/overworld.c).
void Tides_Update(void)
{
    const struct TideBeach *beach;

    if (gPlayerAvatar.tileTransitionState == T_TILE_TRANSITION)
        return;
    beach = GetCurrentBeach();
    if (beach == NULL)
        return;

    if ((sHolding && (gSaveBlock1Ptr->pos.x != sHoldX || gSaveBlock1Ptr->pos.y != sHoldY))
     || (++sTimer % TIDE_CHECK_FRAMES == 0 && GetTideRows() != sRows))
    {
        ApplyTide(beach, TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) != 0, TRUE);
        sNeedsRedraw = TRUE;
    }
    if (sNeedsRedraw)
    {
        DrawWholeMapView();
        sNeedsRedraw = FALSE;
    }
}

// The player stands on sand that is sea at high tide: the TIDE FLATS encounter area.
bool32 Tides_IsPlayerOnFlats(void)
{
    const struct TideBeach *beach = GetCurrentBeach();
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    return beach != NULL && IsInBeach(beach, x, y) && IsBaseWater(x, y)
        && MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET) == MB_SAND;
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
