#ifndef GUARD_CONFIG_DAILY_WEATHER_H
#define GUARD_CONFIG_DAILY_WEATHER_H

// BestRomHackEver Feature Plan Core #45: random daily weather per map (first step of Core #26).
// Each map listed in DAILY_WEATHER_MAPS rolls its weather once per in-game day and keeps it all day. The day
// starts at DAILY_WEATHER_ROLL_HOUR (real-time clock), so the new weather shows from then on, the next time
// the player enters the map. Maps not listed keep their fixed weather from map.json.
// The roll comes from the date and the map, so it needs no save data and is the same every time that day.

#define DAILY_WEATHER_ENABLED    TRUE
#define DAILY_WEATHER_ROLL_HOUR  6

// One line per map: the map, then { weather, percent } pairs that add up to 100.
// To add a map: copy the ROUTE 104 line (both ROUTE 104 north and south are the one map MAP_ROUTE104).
#define DAILY_WEATHER_MAPS                                                                         \
    DAILY_WEATHER_MAP(MAP_ROUTE104, { WEATHER_RAIN,              60 },                             \
                                    { WEATHER_RAIN_THUNDERSTORM, 30 },                             \
                                    { WEATHER_SUNNY,             10 })  /* Chase 2026-12-03 */

#endif // GUARD_CONFIG_DAILY_WEATHER_H
