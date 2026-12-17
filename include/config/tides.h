#ifndef GUARD_CONFIG_TIDES_H
#define GUARD_CONFIG_TIDES_H

// BestRomHackEver Scenes row 87: all tide numbers in one place (src/tides.c). Beaches are listed in src/data/tide_beaches.json.
//
// The formula, from the console's real clock and the moon:
//   height = cos(time since high tide / TIDE_PERIOD) * range
//   range  = TIDE_RANGE_SPRING at new and full moon, TIDE_RANGE_NEAP at the quarter moons, smoothly in between
// The sea is at height 0 halfway. Each row of extra sand shows while the sea is at least that row's depth BELOW 0.

// High tide to high tide: 12 h 25.24 min, in hundredths of a minute. Two highs and two lows a day, ~50 min later each day.
#define TIDE_PERIOD_X100       74524
// A high tide: noon on 2000-01-06, the moon system's reference new moon (at new moon, high tide is around noon and midnight).
#define TIDE_REFERENCE_MINUTES ((5 * 24 + 12) * 60)

#define TIDE_RANGE_SPRING      1000
#define TIDE_RANGE_NEAP        500

#define TIDE_MAX_ROWS          2 // also MAX_ROWS in tools/tides/gen_tide_tiles.py
// Row 1 shows at every low tide: about 5 h at spring tides, under 4 h at neap tides. Row 2 only shows near new and full
// moon (within about 3 days): about 2 h a low tide at its best, less each day.
#define TIDE_ROW_DEPTHS        { 300, 850 }

#define TIDE_CHECK_FRAMES      64 // While walking around, look at the clock about once a second.

#endif // GUARD_CONFIG_TIDES_H
