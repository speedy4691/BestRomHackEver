#include "global.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "event_data.h"
#include "field_weather.h"
#include "pokemon.h"
#include "random.h"
#include "treasure_pickup.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/species.h"
#include "constants/weather.h"

// BestRomHackEver Core #42: the treasure ZIGZAGOON. It can't gain EXP (battle EXP, RARE CANDY and the Daycare check
// MON_DATA_IS_TREASURE) and its Pickup finds only the type-boosting items below.

static enum Item GetTreasureWeatherItem(u32 weather)
{
#define TREASURE_WEATHER(w, item) if (weather == (w)) return (item);
    TREASURE_PICKUP_WEATHER_ITEMS
#undef TREASURE_WEATHER
    return ITEM_NONE;
}

static enum Item GetTreasureMapItem(void)
{
    u32 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    u32 mapNum = gSaveBlock1Ptr->location.mapNum;

    if (mapGroup == MAP_GROUP(MAP_ROUTE104) && mapNum == MAP_NUM(MAP_ROUTE104))
        return gSaveBlock1Ptr->pos.y >= TREASURE_ROUTE104_SOUTH_MIN_Y ? TREASURE_ROUTE104_SOUTH_ITEM : ITEM_NONE;
#define TREASURE_MAP(map, item) if (mapGroup == MAP_GROUP(map) && mapNum == MAP_NUM(map)) return (item);
    TREASURE_PICKUP_MAP_ITEMS
#undef TREASURE_MAP
    return ITEM_NONE;
}

static enum Item GetTreasureItem(void)
{
    enum Item item = GetTreasureWeatherItem(GetSavedWeather());
    if (item == ITEM_NONE)
        item = GetTreasureMapItem();
    return item;
}

// Only spaces the rolls out, so it isn't saved; it starts over after a reset.
static EWRAM_DATA u16 sPickupStepCounter = 0;

void Pickup_OnStep(void)
{
    u32 i;
    bool32 treasureRoll, normalRoll;

    if (InBattlePyramid() || InBattlePike())
        return;
    if (++sPickupStepCounter >= TREASURE_PICKUP_STEP_INTERVAL * PICKUP_STEP_INTERVAL)
        sPickupStepCounter = 0;
    treasureRoll = (sPickupStepCounter % TREASURE_PICKUP_STEP_INTERVAL) == 0;
    normalRoll = PICKUP_BY_STEPS && (sPickupStepCounter % PICKUP_STEP_INTERVAL) == 0;
    if (!treasureRoll && !normalRoll)
        return;

    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        enum Item item = ITEM_NONE;

        if (species == SPECIES_NONE || species == SPECIES_EGG || GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_IS_TREASURE))
        {
            if (treasureRoll && Random() % 1000 < TREASURE_PICKUP_CHANCE_PERMILLE)
                item = GetTreasureItem();
        }
        else if (normalRoll
              && GetMonAbility(mon) == ABILITY_PICKUP
              && Random() % 100 < PICKUP_STEP_CHANCE)
        {
            item = GetPickupTableItem(GetMonData(mon, MON_DATA_LEVEL));
        }
        if (item != ITEM_NONE)
            SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    }
}

// Petalburg 01: the gym aide's gift. Lvl 5, shiny, normal ability slot 1 (PICKUP), marked as treasure.
void GiveTreasureZigzagoon(void)
{
    struct Pokemon mon;
    bool8 isTreasure = TRUE;
    u8 abilityNum = 0;

    CreateRandomMon(&mon, SPECIES_ZIGZAGOON, 5);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    SetMonData(&mon, MON_DATA_IS_TREASURE, &isTreasure);
    SetMonData(&mon, MON_DATA_IS_SHINY, &isTreasure); // Always shiny so it's easy to tell apart (TRUE)
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}
