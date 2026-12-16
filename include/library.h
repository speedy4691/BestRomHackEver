#ifndef GUARD_LIBRARY_H
#define GUARD_LIBRARY_H

// BestRomHackEver RUSTBORO_13: the RUSTBORO LIBRARY's books (also re-read from the NOTEBOOK) and its daily
// RARE SIGHTINGS bulletin, which really boosts rare POKéMON on the routes the player visited most recently.
#include "constants/library.h"

struct WildPokemonInfo;

bool32 Library_IsBookRead(u32 book);
bool32 Library_IsBookCheckedOut(u32 book);
const u8 *Library_GetBookListName(u32 book);
const u8 *Library_GetBookTitle(u32 book);
const u8 *Library_PrepareBookText(u32 book);
void Library_ReadBook(void);
void Library_ShowBulletin(void);
void Library_RecordMapVisit(void);
u32 Library_BoostLandSlot(const struct WildPokemonInfo *info, u32 index);

#endif // GUARD_LIBRARY_H
