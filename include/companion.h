#ifndef GUARD_COMPANION_H
#define GUARD_COMPANION_H

#include "config/companion.h"

// BestRomHackEver Feature Plan Core #66: the COMPANION slot (one POKeMON, gSaveBlock3Ptr->companionMon).
bool32 Companion_Exists(void);
struct Pokemon *Companion_GetMon(void);              // NULL if the slot is empty
void Companion_Set(struct Pokemon *mon);             // any held item goes to the BAG
void Companion_MigrateFromSave(void);                // old saves: the treasure ZIGZAGOON moves out of the party / PC
bool8 Companion_TryFindItemOnStep(enum Item item);   // starts the "found a ... It was put in the BAG" script
void Companion_Nickname(void);                       // special: naming screen for the companion
void Companion_BufferName(void);                     // special: STR_VAR_1 = the companion's nickname

#endif // GUARD_COMPANION_H
