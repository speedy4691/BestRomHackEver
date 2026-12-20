#ifndef GUARD_ROUTE_COMPLETION_H
#define GUARD_ROUTE_COMPLETION_H

// BestRomHackEver Feature Plan Core #70: route completion AIDES (src/route_completion.c).

struct RouteCompletionMap
{
    u8 mapGroup;
    u8 mapNum;
    u16 item; // the vitamin given once every species on the map is caught
};

void RouteCompletion_GetStatus(void);   // special
void RouteCompletion_ClaimReward(void); // special
void RouteCompletion_DebugCatchAll(void); // debug menu: marks every species on the current map as caught

#endif // GUARD_ROUTE_COMPLETION_H
