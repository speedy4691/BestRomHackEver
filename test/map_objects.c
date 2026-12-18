#include "global.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "test/test.h"
#include "constants/event_objects.h"
#include "constants/map_groups.h"
#include "../src/data/map_group_count.h"

extern const struct MapHeader *const *const gMapGroups[];

// FireRed's sprites are left out of an Emerald build. An NPC that uses one is invisible or reboots the game.
TEST("Every object on every map has a sprite in this build")
{
    u32 group, num, i, missing = 0;

    for (group = 0; group < MAP_GROUPS_COUNT; group++)
    {
        // FireRed's map groups are empty slots in an Emerald build.
        if (gMapGroups[group] == NULL)
            continue;
        for (num = 0; num < MAP_GROUP_COUNT[group]; num++)
        {
            const struct MapEvents *events = Overworld_GetMapHeaderByGroupAndId(group, num)->events;

            if (events == NULL)
                continue;
            for (i = 0; i < events->objectEventCount; i++)
            {
                u32 graphicsId = events->objectEvents[i].graphicsId;

                if (graphicsId == OBJ_EVENT_GFX_NINJA_BOY || graphicsId >= NUM_OBJ_EVENT_GFX || graphicsId == OBJ_EVENT_GFX_BARD)
                    continue;
                // The fallback for a missing sprite.
                if (GetObjectEventGraphicsInfo(graphicsId) == GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_NINJA_BOY))
                {
                    Test_MgbaPrintf("map %d.%d object %d: sprite %d is missing", group, num, i + 1, graphicsId);
                    missing++;
                }
            }
        }
    }
    EXPECT_EQ(missing, 0);
}
