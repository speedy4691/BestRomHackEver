// BestRomHackEver Scenes row 78: the ROUTE 104 DRAGON GATE, a moon puzzle.
// Seen from above the NORTH POLE: the SUN is north of the stone EARTH and the moon circles the EARTH
// counterclockwise, so going round from the SUN side (new moon) it passes west (first quarter), south (full) and
// east (last quarter). The player puts a MOON orb on one of 8 pedestals; the gate opens when it's the pedestal of
// tonight's real phase (GetMoonPhase, the same one the START menu shows), and then stays open for good.
#include "global.h"
#include "dragon_gate.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "moon.h"
#include "string_util.h"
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

// Special: moves the orb to pedestal VAR_0x8004 (enum MoonPhase). Returns TRUE if that's where the moon is tonight.
u16 DragonGate_PlaceOrb(void)
{
    u32 phase = gSpecialVar_0x8004;

    VarSet(VAR_DRAGON_GATE_ORB, phase + 1);
    DragonGate_ApplyState();
    DrawWholeMapView();
    return phase == GetMoonPhase();
}

// Debug: {STR_VAR_1} = tonight's phase.
void DragonGate_BufferPhaseName(void)
{
    StringCopy(gStringVar1, gMoonPhaseNames[GetMoonPhase()]);
}
