#ifndef GUARD_TREASURE_PICKUP_H
#define GUARD_TREASURE_PICKUP_H

#include "config/pickup.h"

// BestRomHackEver Core #42 / #47: treasure ZIGZAGOON and step-based Pickup (include/config/pickup.h).
enum Item GetPickupTableItem(u32 level); // src/battle_script_commands.c: one roll on the vanilla Pickup table
bool8 Pickup_OnStep(void); // called on every player step (field_control_avatar.c); TRUE = started a script
void GiveTreasureZigzagoon(void); // special: VAR_RESULT = MON_GIVEN_TO_PARTY / MON_GIVEN_TO_PC / MON_CANT_GIVE
                                 // (Core #66: always the COMPANION slot, reported as MON_GIVEN_TO_PARTY)

#endif // GUARD_TREASURE_PICKUP_H
