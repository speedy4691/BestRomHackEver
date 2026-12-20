#include "global.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "companion.h"
#include "event_object_movement.h"
#include "pokedex.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "pokemon.h"
#include "random.h"
#include "treasure_pickup.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/species.h"
#include "constants/weather.h"

// BestRomHackEver Core #42 / #66: the treasure ZIGZAGOON (the COMPANION). It can't gain EXP (battle EXP, RARE CANDY
// and the Daycare check MON_DATA_IS_TREASURE). Its Pickup rolls separately for the type-boosting items below and for
// general items from the vanilla Pickup table (rates in include/config/pickup.h).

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
static EWRAM_DATA u8 sPickupWalkedSteps = 0; // walked (not run) since the companion's last roll

// V17: walking raises the companion's chances (TREASURE_PICKUP_WALK_MULTIPLIER).
static bool32 RollCompanionPickup(u32 permille)
{
    u32 weight = TREASURE_PICKUP_STEP_INTERVAL + sPickupWalkedSteps * (TREASURE_PICKUP_WALK_MULTIPLIER - 1);

    return Random() % (1000 * TREASURE_PICKUP_STEP_INTERVAL) < permille * weight;
}

// Core #66: the companion's two separate rolls (config/pickup.h). The type-boosting item wins if both hit.
static enum Item GetCompanionPickupItem(void)
{
    struct Pokemon *mon = Companion_GetMon();
    enum Item typeItem = GetTreasureItem();
    bool32 typeHit = typeItem != ITEM_NONE && RollCompanionPickup(TREASURE_PICKUP_CHANCE_PERMILLE);
    bool32 generalHit = RollCompanionPickup(TREASURE_PICKUP_GENERAL_PERMILLE);

    if (typeHit)
        return typeItem;
    if (generalHit && mon != NULL)
        return GetPickupTableItem(GetMonData(mon, MON_DATA_LEVEL));
    return ITEM_NONE;
}

// Returns TRUE if it started a script (the companion found something).
bool8 Pickup_OnStep(void)
{
    u32 i;
    bool32 treasureRoll, normalRoll;

    if (InBattlePyramid() || InBattlePike())
        return FALSE;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_ON_FOOT) && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH))
        sPickupWalkedSteps++;
    if (++sPickupStepCounter >= TREASURE_PICKUP_STEP_INTERVAL * PICKUP_STEP_INTERVAL)
        sPickupStepCounter = 0;
    treasureRoll = (sPickupStepCounter % TREASURE_PICKUP_STEP_INTERVAL) == 0;
    normalRoll = PICKUP_BY_STEPS && (sPickupStepCounter % PICKUP_STEP_INTERVAL) == 0;
    if (!treasureRoll && !normalRoll)
        return FALSE;

    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        enum Item item = ITEM_NONE;

        if (species == SPECIES_NONE || species == SPECIES_EGG || GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_IS_TREASURE))
        {
            // Core #66: the treasure ZIGZAGOON finds items from the COMPANION slot (below), not from the party.
            if (!COMPANION_ENABLED && treasureRoll && Random() % 1000 < TREASURE_PICKUP_CHANCE_PERMILLE)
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

    // Core #66: the companion never holds items, so it's never blocked; what it finds goes straight to the BAG.
    // V15: no rolls on a bike (the companion isn't out, and fast steps would farm items).
    if (treasureRoll)
    {
        enum Item item = ITEM_NONE;

        if (Companion_Exists() && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_BIKE))
            item = GetCompanionPickupItem();
        sPickupWalkedSteps = 0;
        if (item != ITEM_NONE)
            return Companion_TryFindItemOnStep(item);
    }
    return FALSE;
}

// PETALBURG_05 rework 2: the RESEARCH AIDE's gift at the west exit. Lvl 5, shiny, normal ability slot 1 (PICKUP), marked as treasure.
// Core #66: it goes straight into the COMPANION slot (VAR_RESULT = MON_GIVEN_TO_PARTY, so the gift script's party
// path plays); without the companion system it's a normal gift (party, or the PC when the party is full).
void GiveTreasureZigzagoon(void)
{
    struct Pokemon mon;
    bool8 isTreasure = TRUE;
    u8 abilityNum = 0;

    CreateRandomMon(&mon, SPECIES_ZIGZAGOON, 5);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    SetMonData(&mon, MON_DATA_IS_TREASURE, &isTreasure);
    SetMonData(&mon, MON_DATA_IS_SHINY, &isTreasure); // Always shiny so it's easy to tell apart (TRUE)
    if (COMPANION_ENABLED)
    {
        u32 species = SPECIES_ZIGZAGOON;
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_SEEN);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
        Companion_Set(&mon);
        UpdateFollowingPokemon(); // it starts following right away
        gSpecialVar_Result = MON_GIVEN_TO_PARTY;
        return;
    }
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}
