// BestRomHackEver Feature Plan Core #70: route completion.
// Once PROF. BIRCH has told the player about it (FLAG_ROUTE_COMPLETION_STARTED, Story dialogue 3869), a BIRCH's
// AIDE stands on every map with wild POKeMON (object events added by tools/route_completion.py, script in
// data/scripts/route_completion.inc). Talking to the AIDE: "X of Y" caught; once all are caught, the map's vitamin,
// once; afterwards a done line. A species counts once its POKeDEX caught flag is set (caught anywhere).
// The species are read from the map's wild tables at run time (WildEncounter_GetMapDexNums), so Y follows the
// encounter tables. The vitamin per map is the data table src/data/route_completion.h.
//
// The AIDE objects use FLAG_ROUTE_COMPLETION_STARTED as their object flag, but the other way round from every
// other object: they're hidden until the flag is set (IsObjectEventTemplateHidden in src/event_object_movement.c).
#include "global.h"
#include "route_completion.h"
#include "event_data.h"
#include "item.h"
#include "pokedex.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/items.h"

#include "data/route_completion.h"

#define MAX_MAP_SPECIES 64

STATIC_ASSERT(ARRAY_COUNT(sRouteCompletionMaps) <= FLAG_ROUTE_REWARDS_1_COUNT + FLAG_ROUTE_REWARDS_2_COUNT, TooManyRouteCompletionMaps);

enum
{
    ROUTE_STATUS_INCOMPLETE,
    ROUTE_STATUS_REWARD_READY,
    ROUTE_STATUS_DONE,
    ROUTE_STATUS_NO_MAP, // the current map isn't in the table
};

static s32 GetCurrentMapRow(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRouteCompletionMaps); i++)
    {
        if (sRouteCompletionMaps[i].mapGroup == gSaveBlock1Ptr->location.mapGroup
         && sRouteCompletionMaps[i].mapNum == gSaveBlock1Ptr->location.mapNum)
            return i;
    }
    return -1;
}

// The reward flags are two ranges of flags (include/constants/flags.h); a row's flag follows from its position.
static u32 GetRewardFlag(u32 row)
{
    if (row < FLAG_ROUTE_REWARDS_1_COUNT)
        return FLAG_ROUTE_REWARDS_1_START + row;
    return FLAG_ROUTE_REWARDS_2_START + row - FLAG_ROUTE_REWARDS_1_COUNT;
}

// Sets VAR_RESULT (ROUTE_STATUS_*), STR_VAR_1 = species caught, STR_VAR_2 = species on the map,
// STR_VAR_3 = the vitamin's name and VAR_0x8004 = the vitamin.
void RouteCompletion_GetStatus(void)
{
    u16 dexNums[MAX_MAP_SPECIES];
    s32 row = GetCurrentMapRow();
    u32 i, total, caught = 0;

    if (row < 0)
    {
        gSpecialVar_Result = ROUTE_STATUS_NO_MAP;
        return;
    }
    total = WildEncounter_GetMapDexNums(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum,
                                        dexNums, MAX_MAP_SPECIES);
    for (i = 0; i < total; i++)
    {
        if (GetSetPokedexFlag(dexNums[i], FLAG_GET_CAUGHT))
            caught++;
    }
    ConvertIntToDecimalStringN(gStringVar1, caught, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 2);
    CopyItemName(sRouteCompletionMaps[row].item, gStringVar3);
    gSpecialVar_0x8004 = sRouteCompletionMaps[row].item;

    if (FlagGet(GetRewardFlag(row)))
        gSpecialVar_Result = ROUTE_STATUS_DONE;
    else if (caught == total)
        gSpecialVar_Result = ROUTE_STATUS_REWARD_READY;
    else
        gSpecialVar_Result = ROUTE_STATUS_INCOMPLETE;
}

void RouteCompletion_ClaimReward(void)
{
    s32 row = GetCurrentMapRow();

    if (row >= 0)
        FlagSet(GetRewardFlag(row));
}

void RouteCompletion_DebugCatchAll(void)
{
    u16 dexNums[MAX_MAP_SPECIES];
    u32 i, total = WildEncounter_GetMapDexNums(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum,
                                               dexNums, MAX_MAP_SPECIES);

    for (i = 0; i < total; i++)
    {
        GetSetPokedexFlag(dexNums[i], FLAG_SET_SEEN);
        GetSetPokedexFlag(dexNums[i], FLAG_SET_CAUGHT);
    }
}
