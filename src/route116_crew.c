#include "global.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "fieldmap.h"
#include "malloc.h"
#include "script.h"
#include "script_movement.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"

// Story dialogue 3810-3811: after the track is cleared, two of the crew and the EXECUTIVE walk up to the player, wherever
// the last fight was. The EXECUTIVE stops between the player and one employee, so turning away from the player means
// facing the crew.

#define RADIUS_X 14
#define RADIUS_Y 10
#define AREA_W   (RADIUS_X * 2 + 1)
#define AREA_H   (RADIUS_Y * 2 + 1)
#define UNREACHED 0xFF
#define MAX_STEPS 40

enum { CREW_EMPLOYEE, CREW_EXECUTIVE, CREW_LISTENER, CREW_COUNT };

static const u8 sCrewLocalIds[CREW_COUNT] = { LOCALID_ROUTE116_CREW, LOCALID_ROUTE116_EXECUTIVE, LOCALID_ROUTE116_CREW_3 };

EWRAM_DATA static u8 sCrewMovement[CREW_COUNT][MAX_STEPS + 2] = {0};
EWRAM_DATA static u8 sCrewTurn[2][2] = {0};
EWRAM_DATA static u8 sEmployeeSide = 0; // where they stand, seen from the player
EWRAM_DATA static u8 sExecutiveSide = 0;

static struct ObjectEvent *GetCrew(u32 crew)
{
    u32 id = GetObjectEventIdByLocalIdAndMap(sCrewLocalIds[crew], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    return id == OBJECT_EVENTS_COUNT ? NULL : &gObjectEvents[id];
}

static bool32 IsTileFree(s32 x, s32 y)
{
    u32 i;

    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];

        if (!object->active || object->currentCoords.x != x || object->currentCoords.y != y)
            continue;
        if (object->localId != sCrewLocalIds[CREW_EMPLOYEE] && object->localId != sCrewLocalIds[CREW_EXECUTIVE]
         && object->localId != sCrewLocalIds[CREW_LISTENER])
            return FALSE;
    }
    return TRUE;
}

// Steps from every tile around the player to (x, y).
static void FillDistances(u8 *dist, s32 left, s32 top, s32 x, s32 y)
{
    u16 *queue;
    u32 head = 0, tail = 0, dir;

    memset(dist, UNREACHED, AREA_W * AREA_H);
    if (x < left || y < top || x >= left + AREA_W || y >= top + AREA_H)
        return;
    queue = Alloc(AREA_W * AREA_H * sizeof(u16));
    dist[(y - top) * AREA_W + x - left] = 0;
    queue[tail++] = (y - top) * AREA_W + x - left;
    while (head < tail)
    {
        u32 cell = queue[head++];

        for (dir = DIR_SOUTH; dir <= DIR_EAST; dir++)
        {
            s32 nx = (s32)(cell % AREA_W) + gDirectionToVectors[dir].x;
            s32 ny = (s32)(cell / AREA_W) + gDirectionToVectors[dir].y;
            u32 next = ny * AREA_W + nx;

            if (nx < 0 || ny < 0 || nx >= AREA_W || ny >= AREA_H || dist[next] != UNREACHED || !IsTileFree(left + nx, top + ny))
                continue;
            dist[next] = dist[cell] + 1;
            queue[tail++] = next;
        }
    }
    Free(queue);
}

static u32 GetDistance(const u8 *dist, s32 left, s32 top, s32 x, s32 y)
{
    if (x < left || y < top || x >= left + AREA_W || y >= top + AREA_H)
        return UNREACHED;
    return dist[(y - top) * AREA_W + x - left];
}

static void WalkCrewTo(u32 crew, u8 *dist, s32 left, s32 top, s32 x, s32 y, u32 facing)
{
    struct ObjectEvent *object = GetCrew(crew);
    u8 *movement = sCrewMovement[crew];
    u32 steps = 0, dir;
    s32 cx, cy;

    if (object == NULL)
        return;
    cx = object->currentCoords.x;
    cy = object->currentCoords.y;
    FillDistances(dist, left, top, x, y);
    while ((cx != x || cy != y) && steps < MAX_STEPS)
    {
        u32 here = GetDistance(dist, left, top, cx, cy);

        for (dir = DIR_SOUTH; dir <= DIR_EAST; dir++)
        {
            if (here != UNREACHED && GetDistance(dist, left, top, cx + gDirectionToVectors[dir].x, cy + gDirectionToVectors[dir].y) + 1 == here)
                break;
        }
        if (dir > DIR_EAST)
            break; // no way through: stay
        movement[steps++] = GetWalkNormalMovementAction(dir);
        cx += gDirectionToVectors[dir].x;
        cy += gDirectionToVectors[dir].y;
    }
    movement[steps++] = GetFaceDirectionMovementAction(facing);
    movement[steps] = MOVEMENT_ACTION_STEP_END;
    ScriptMovement_StartObjectMovementScript(sCrewLocalIds[crew], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, movement);
}

static void TurnObject(u32 slot, u32 localId, u32 dir)
{
    sCrewTurn[slot][0] = GetWalkInPlaceFasterMovementAction(dir);
    sCrewTurn[slot][1] = MOVEMENT_ACTION_STEP_END;
    ScriptMovement_StartObjectMovementScript(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, sCrewTurn[slot]);
}

// callnative; follow with waitmovement for the three of them.
void Route116_CrewWalkUp(struct ScriptContext *ctx)
{
    s32 px = gSaveBlock1Ptr->pos.x + MAP_OFFSET, py = gSaveBlock1Ptr->pos.y + MAP_OFFSET;
    s32 left = px - RADIUS_X, top = py - RADIUS_Y;
    struct ObjectEvent *employee = GetCrew(CREW_EMPLOYEE), *executive = GetCrew(CREW_EXECUTIVE);
    u8 *dist = Alloc(AREA_W * AREA_H);
    u32 dir, best = 0xFFFF;
    bool32 listener = FALSE;

    sEmployeeSide = DIR_NONE;
    sExecutiveSide = DIR_NONE;
    if (executive != NULL)
    {
        FillDistances(dist, left, top, executive->currentCoords.x, executive->currentCoords.y);
        for (dir = DIR_SOUTH; dir <= DIR_EAST; dir++)
        {
            s32 x = px + gDirectionToVectors[dir].x, y = py + gDirectionToVectors[dir].y;
            u32 score = GetDistance(dist, left, top, x, y);
            bool32 room;

            if (score == UNREACHED)
                continue;
            room = GetDistance(dist, left, top, x + gDirectionToVectors[dir].x, y + gDirectionToVectors[dir].y) != UNREACHED;
            if (!room)
                score += 0x100; // only if no side has space for an employee behind the EXECUTIVE
            if (score < best)
            {
                best = score;
                sExecutiveSide = dir;
                listener = room;
            }
        }
    }
    if (employee != NULL)
    {
        best = UNREACHED;
        FillDistances(dist, left, top, employee->currentCoords.x, employee->currentCoords.y);
        for (dir = DIR_SOUTH; dir <= DIR_EAST; dir++)
        {
            u32 score = GetDistance(dist, left, top, px + gDirectionToVectors[dir].x, py + gDirectionToVectors[dir].y);

            if (dir != sExecutiveSide && score < best)
            {
                best = score;
                sEmployeeSide = dir;
            }
        }
    }
    if (sEmployeeSide != DIR_NONE)
        WalkCrewTo(CREW_EMPLOYEE, dist, left, top, px + gDirectionToVectors[sEmployeeSide].x, py + gDirectionToVectors[sEmployeeSide].y, GetOppositeDirection(sEmployeeSide));
    if (sExecutiveSide != DIR_NONE)
    {
        s32 dx = gDirectionToVectors[sExecutiveSide].x, dy = gDirectionToVectors[sExecutiveSide].y;

        WalkCrewTo(CREW_EXECUTIVE, dist, left, top, px + dx, py + dy, GetOppositeDirection(sExecutiveSide));
        if (listener)
            WalkCrewTo(CREW_LISTENER, dist, left, top, px + dx * 2, py + dy * 2, GetOppositeDirection(sExecutiveSide));
    }
    Free(dist);
}

// callnative: the player looks at the employee who talks first.
void Route116_FaceEmployee(struct ScriptContext *ctx)
{
    if (sEmployeeSide != DIR_NONE)
        TurnObject(0, LOCALID_PLAYER, sEmployeeSide);
}

// callnative: the EXECUTIVE turns away from the player, to the crew.
void Route116_ExecutiveFacesCrew(struct ScriptContext *ctx)
{
    if (sExecutiveSide == DIR_NONE)
        return;
    TurnObject(0, LOCALID_PLAYER, sExecutiveSide);
    TurnObject(1, sCrewLocalIds[CREW_EXECUTIVE], sExecutiveSide);
}
