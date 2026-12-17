// BestRomHackEver Scenes row 78: the ROUTE 104 DRAGON GATE, a moon puzzle.
// Seen from above the NORTH POLE: the SUN is north of the stone EARTH and the moon circles the EARTH
// counterclockwise, so going round from the SUN side (new moon) it passes west (first quarter), south (full) and
// east (last quarter). The player puts a MOON orb on one of 8 pedestals; the gate opens when it's the pedestal of
// tonight's real phase (GetMoonPhase, the same one the START menu shows), and then stays open for good.
// V17: quarters, crescents and gibbous moons also accept the mirrored pedestal (the same angle on the other side), a
// wrong answer locks the puzzle until the next real day, and reading the gate shows tonight's moon.
#include "global.h"
#include "dragon_gate.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "menu.h"
#include "moon.h"
#include "rtc.h"
#include "script_menu.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/metatile_labels.h"

static const struct { u8 x, y; } sPedestals[MOON_PHASE_COUNT] =
{
    [MOON_NEW]             = { 20, 3 }, // between the SUN and the EARTH
    [MOON_WAXING_CRESCENT] = { 18, 3 },
    [MOON_FIRST_QUARTER]   = { 18, 5 }, // right angle, west
    [MOON_WAXING_GIBBOUS]  = { 18, 7 },
    [MOON_FULL]            = { 20, 7 }, // opposite the SUN
    [MOON_WANING_GIBBOUS]  = { 22, 7 },
    [MOON_LAST_QUARTER]    = { 22, 5 }, // right angle, east
    [MOON_WANING_CRESCENT] = { 22, 3 },
};

#define GATE_X 16
#define GATE_Y 3

// Draws the orb and the gate from the save (map load, and after every change).
void DragonGate_ApplyState(void)
{
    u32 i;
    u32 orb = VarGet(VAR_DRAGON_GATE_ORB);

    for (i = 0; i < MOON_PHASE_COUNT; i++)
    {
        u32 metatile = (orb == i + 1) ? METATILE_Rustboro_DragonGate_PedestalMoon : METATILE_Rustboro_DragonGate_Pedestal;
        MapGridSetMetatileIdAt(sPedestals[i].x + MAP_OFFSET, sPedestals[i].y + MAP_OFFSET, metatile | MAPGRID_IMPASSABLE);
    }
    if (FlagGet(FLAG_DRAGON_GATE_OPEN))
        MapGridSetMetatileIdAt(GATE_X + MAP_OFFSET, GATE_Y + MAP_OFFSET, METATILE_General_Grass);
    else
        MapGridSetMetatileIdAt(GATE_X + MAP_OFFSET, GATE_Y + MAP_OFFSET, METATILE_Rustboro_DragonGate_Closed | MAPGRID_IMPASSABLE);
}

// The console's real date, like GetMoonPhase (debug time jumps don't move it). Never 0, which means "not locked".
static u32 GetRealDay(void)
{
    struct SiiRtcInfo rtc;

    RtcGetInfo(&rtc);
    return RtcGetDayCount(&rtc) + 1;
}

// Special: moves the orb to pedestal VAR_0x8004 (enum MoonPhase). Returns TRUE if that's where the moon is tonight, or its mirror image.
u16 DragonGate_PlaceOrb(void)
{
    u32 phase = gSpecialVar_0x8004;

    VarSet(VAR_DRAGON_GATE_ORB, phase + 1);
    DragonGate_ApplyState();
    DrawWholeMapView();
    // NEW and FULL are their own mirror image, so they still have one right answer.
    if (phase == GetMoonPhase() || (MOON_PHASE_COUNT - phase) % MOON_PHASE_COUNT == GetMoonPhase())
        return TRUE;
    VarSet(VAR_DRAGON_GATE_LOCK_DAY, GetRealDay());
    return FALSE;
}

// Special: TRUE on the real day of a wrong answer.
u16 DragonGate_IsLockedToday(void)
{
    return VarGet(VAR_DRAGON_GATE_LOCK_DAY) == GetRealDay();
}

// {STR_VAR_1} = tonight's phase.
void DragonGate_BufferPhaseName(void)
{
    StringCopy(gStringVar1, gMoonPhaseNames[GetMoonPhase()]);
}

#define PICTURE_TILES    8
#define PICTURE_CENTER   (PICTURE_TILES * 8 / 2)
#define MOON_RADIUS      26
#define COLOR_LIT        1 // gStandardMenuPalette: white
#define COLOR_SKY        2 // dark gray
#define COLOR_CRATER     3 // light gray
#define COLOR_SHADE      8 // blue: the side the SUN doesn't light

static EWRAM_DATA u8 sMoonWindowId = 0;

// A window with tonight's moon, drawn row by row: the lit part runs from the moon's edge to a half-ellipse whose width
// is the cosine of the phase angle. Northern hemisphere, like the stone EARTH: a waxing moon is lit on the right.
void DragonGate_ShowMoon(void)
{
    static const s8 sTerminator[MOON_PHASE_COUNT] = { 100, 71, 0, -71, -100, -71, 0, 71 }; // cos(phase * 45 degrees), in %
    static const struct { s8 x, y; u8 size; } sCraters[] = { {-10, -12, 5}, {6, -5, 7}, {-8, 6, 6}, {9, 12, 4}, {-1, 17, 3} };
    u32 phase = GetMoonPhase();
    s32 y, i;

    sMoonWindowId = CreateWindowFromRect(10, 2, PICTURE_TILES, PICTURE_TILES);
    SetStandardWindowBorderStyle(sMoonWindowId, FALSE);
    FillWindowPixelBuffer(sMoonWindowId, PIXEL_FILL(COLOR_SKY));
    for (y = -MOON_RADIUS; y <= MOON_RADIUS; y++)
    {
        s32 half = Sqrt(MOON_RADIUS * MOON_RADIUS - y * y);
        s32 edge = half * sTerminator[phase] / 100;
        s32 left = (phase <= MOON_FULL) ? edge : -half;
        s32 right = (phase <= MOON_FULL) ? half : -edge;

        FillWindowPixelRect(sMoonWindowId, PIXEL_FILL(COLOR_SHADE), PICTURE_CENTER - half, PICTURE_CENTER + y, half * 2 + 1, 1);
        if (phase == MOON_NEW || right <= left)
            continue;
        FillWindowPixelRect(sMoonWindowId, PIXEL_FILL(COLOR_LIT), PICTURE_CENTER + left, PICTURE_CENTER + y, right - left + 1, 1);
        for (i = 0; i < (s32)ARRAY_COUNT(sCraters); i++) // craters only show on the lit part
        {
            s32 x1 = sCraters[i].x, x2 = sCraters[i].x + sCraters[i].size - 1;

            if (y < sCraters[i].y || y >= sCraters[i].y + sCraters[i].size)
                continue;
            if (y == sCraters[i].y || y == sCraters[i].y + sCraters[i].size - 1)
                x1++, x2--;
            x1 = max(x1, left);
            x2 = min(x2, right);
            if (x1 <= x2)
                FillWindowPixelRect(sMoonWindowId, PIXEL_FILL(COLOR_CRATER), PICTURE_CENTER + x1, PICTURE_CENTER + y, x2 - x1 + 1, 1);
        }
    }
    CopyWindowToVram(sMoonWindowId, COPYWIN_FULL);
}

void DragonGate_HideMoon(void)
{
    ClearStdWindowAndFrame(sMoonWindowId, TRUE);
    RemoveWindow(sMoonWindowId);
}
