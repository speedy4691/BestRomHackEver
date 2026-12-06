#ifndef GUARD_CONFIG_PETALBURG_WOODS_H
#define GUARD_CONFIG_PETALBURG_WOODS_H

// BestRomHackEver Scenes PETALBURG_WOODS_03 (2026-12-03): the WOODS are getting sick because CELEBI was taken.
// Code: src/petalburg_woods.c. Turn a setting off with FALSE / 100 when the forest recovers (story point TBD).

// Perpetual dusk: the WOODS keep the evening tint whatever the clock says. Lighting only: the clock,
// time-of-day encounters and anything else that reads the time are unchanged.
#define SICK_FOREST_ALWAYS_DUSK       TRUE

// Sick POKéMON: wild POKéMON met in the WOODS (grass, fishing) start battles with this % of their max HP.
// Red-eyed POKéMON (the BRELOOM) are not affected. 100 = off.
#define SICK_FOREST_WILD_CONFUSED   TRUE  // Playtest 2026-12-04: wild WOODS POKeMON also start the battle confused
#define SICK_FOREST_WILD_HP_PERCENT   80

#endif // GUARD_CONFIG_PETALBURG_WOODS_H
