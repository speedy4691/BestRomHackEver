#ifndef GUARD_MOON_H
#define GUARD_MOON_H

// Off-roadmap Q2: moon phases from the console's real calendar date.

enum MoonPhase
{
    MOON_NEW,
    MOON_WAXING_CRESCENT,
    MOON_FIRST_QUARTER,
    MOON_WAXING_GIBBOUS,
    MOON_FULL,
    MOON_WANING_GIBBOUS,
    MOON_LAST_QUARTER,
    MOON_WANING_CRESCENT,
    MOON_PHASE_COUNT,
};

#define SYNODIC_MONTH_HOURS_X100 70873  // 29.5306 days * 24 h, in hundredths of an hour

extern const u8 *const gMoonPhaseNames[MOON_PHASE_COUNT];

u32 GetMoonAge(void);
enum MoonPhase GetMoonPhase(void);
bool32 IsFullMoonNight(void);
u32 GetMoonlitNightTint(void);
enum Species TryGetFullMoonSpecies(enum Species species);

// Debug only; not saved. MOON_PHASE_COUNT clears the override (use real date).
void SetMoonPhaseOverride(u32 phase);

#endif // GUARD_MOON_H
