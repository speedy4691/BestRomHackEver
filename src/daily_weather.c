// BestRomHackEver Feature Plan Core #45: random daily weather per map. Table: include/config/daily_weather.h.
// SetSavedWeatherFromCurrMapHeader (src/field_weather_effect.c) asks DailyWeather_Get for the map's weather each
// time a map loads (warp or walking across a connection), so the weather only changes on map entry.
#include "global.h"
#include "daily_weather.h"
#include "rtc.h"
#include "config/daily_weather.h"
#include "constants/maps.h"
#include "constants/map_groups.h"
#include "constants/weather.h"

struct DailyWeatherChance
{
    u8 weather;
    u8 percent;
};

struct DailyWeatherMap
{
    u16 map; // MAP_GROUP << 8 | MAP_NUM, as in the MAP_* constants
    u8 count;
    const struct DailyWeatherChance *chances;
};

#define DAILY_WEATHER_MAP(mapId, ...)                                                               \
    {                                                                                               \
        .map = (mapId),                                                                             \
        .count = ARRAY_COUNT(((const struct DailyWeatherChance[]){ __VA_ARGS__ })),                 \
        .chances = (const struct DailyWeatherChance[]){ __VA_ARGS__ },                              \
    },

static const struct DailyWeatherMap sDailyWeatherMaps[] =
{
    DAILY_WEATHER_MAPS
};

#undef DAILY_WEATHER_MAP

// The in-game day number: it ticks over at DAILY_WEATHER_ROLL_HOUR, not midnight.
static u32 GetWeatherDay(void)
{
    s32 days;

    RtcCalcLocalTime();
    days = gLocalTime.days;
    if (gLocalTime.hours < DAILY_WEATHER_ROLL_HOUR)
        days--;
    return (u32)days;
}

// Same day + same map = same number 0-99 (a fixed hash, not the game's RNG).
static u32 GetDailyRoll(u32 day, u32 map)
{
    u32 x = day * 0x9E3779B1u ^ (map * 0x85EBCA77u);

    x ^= x >> 15;
    x *= 0x2C1B3C6Du;
    x ^= x >> 12;
    x *= 0x297A2D39u;
    x ^= x >> 15;
    return x % 100;
}

// Returns the weather this map has today, or defaultWeather if the map isn't in the table.
u32 DailyWeather_Get(u32 mapGroup, u32 mapNum, u32 defaultWeather)
{
    u32 map = (mapGroup << 8) | mapNum;
    u32 i, j, roll, total;

    if (!DAILY_WEATHER_ENABLED)
        return defaultWeather;

    for (i = 0; i < ARRAY_COUNT(sDailyWeatherMaps); i++)
    {
        if (sDailyWeatherMaps[i].map != map)
            continue;

        roll = GetDailyRoll(GetWeatherDay(), map);
        total = 0;
        for (j = 0; j < sDailyWeatherMaps[i].count; j++)
        {
            total += sDailyWeatherMaps[i].chances[j].percent;
            if (roll < total)
                return sDailyWeatherMaps[i].chances[j].weather;
        }
        return defaultWeather; // percentages add up to less than 100
    }
    return defaultWeather;
}
