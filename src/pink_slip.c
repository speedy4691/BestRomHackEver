// BestRomHackEver Scenes row 83: the ROUTE 115 COLLECTOR's pink-slip battle (data/maps/Route115/scripts.inc).
#include "global.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "item.h"
#include "load_save.h"
#include "mail.h"
#include "new_game.h"
#include "overworld.h"
#include "pink_slip.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "save.h"
#include "starter_choose.h"
#include "string_util.h"

// Saves without asking. Skipped when the save file on the cartridge is from another playthrough (a new game that was
// never saved): the START menu asks before overwriting that one, so a script must not wipe it silently.
void PinkSlip_Autosave(void)
{
    if (gDifferentSaveFile)
        return;
    SaveMapView();
    IncrementGameStat(GAME_STAT_SAVED_GAME);
    TrySavingData(SAVE_NORMAL);
}

STATIC_ASSERT(sizeof(struct BoxPokemon) == sizeof(((struct SaveBlock3 *)0)->pinkSlipMon), PinkSlipMonSize);

// The POKéMON he took, for the later rematch that gives it back. Species NONE = he has none.
struct BoxPokemon *PinkSlip_GetStoredMon(void)
{
    return (struct BoxPokemon *)gSaveBlock3Ptr->pinkSlipMon;
}

static bool32 IsHatched(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG);
}

// Special: the COLLECTOR takes a random party POKeMON (not a starter, an EGG or the last one; the companion ZIGZAGOON
// isn't in the party). Its held item goes back to the BAG. {STR_VAR_1} = its nickname. Returns FALSE if none qualifies.
u16 PinkSlip_TakeRandomMon(void)
{
    u32 i, item, hatched = 0, count = 0;
    u8 eligible[PARTY_SIZE];
    struct Pokemon *mon;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        mon = &gParties[B_TRAINER_PLAYER][i];
        if (!IsHatched(mon))
            continue;
        hatched++;
        if (!IsStarterLineSpecies(GetMonData(mon, MON_DATA_SPECIES)))
            eligible[count++] = i;
    }
    if (hatched < 2 || count == 0)
        return FALSE;

    mon = &gParties[B_TRAINER_PLAYER][eligible[Random() % count]];
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    item = GetMonData(mon, MON_DATA_HELD_ITEM);
    if (ItemIsMail(item))
        TakeMailFromMon(mon);
    else if (item != ITEM_NONE)
        AddBagItem(item, 1);
    item = ITEM_NONE;
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    *PinkSlip_GetStoredMon() = mon->box;
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    UpdateFollowingPokemon();
    return TRUE;
}
