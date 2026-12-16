// BestRomHackEver Feature Plan Core #66: the COMPANION slot.
// The treasure ZIGZAGOON (Core #42) lives here instead of in the 6-POKeMON party (settings: config/companion.h).
// - Saved in gSaveBlock3Ptr->companionMon (one struct Pokemon, 100 bytes).
// - Never battles; not in the party, so it doesn't count for whiteouts, gym gates or the party count.
// - Its step-based treasure Pickup (src/treasure_pickup.c) puts the item straight into the BAG with a message.
// - Party screen: a small icon in the first slot (src/party_menu.c). Follower: GetFirstLiveMon returns it
//   (src/event_object_movement.c). EXP SHARE PARTY mode: one extra share, banked in the EXP EXTRACTOR
//   (src/exp_share.c, src/battle_script_commands.c).
#include "global.h"
#include "companion.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "item.h"
#include "main.h"
#include "naming_screen.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "string_util.h"
#include "constants/items.h"

STATIC_ASSERT(sizeof(struct Pokemon) == sizeof(((struct SaveBlock3 *)0)->companionMon), CompanionSlotSize);

extern const u8 EventScript_CompanionFoundItem[];

struct Pokemon *Companion_GetMon(void)
{
    struct Pokemon *mon = (struct Pokemon *)gSaveBlock3Ptr->companionMon;

    if (!COMPANION_ENABLED || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return NULL;
    return mon;
}

bool32 Companion_Exists(void)
{
    return Companion_GetMon() != NULL;
}

void Companion_Set(struct Pokemon *mon)
{
    struct Pokemon *slot = (struct Pokemon *)gSaveBlock3Ptr->companionMon;
    enum Item heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
    enum Item none = ITEM_NONE;

    *slot = *mon;
    // It never holds items: anything it was holding goes to the BAG (lost only if that pocket is full).
    if (heldItem != ITEM_NONE)
    {
        AddBagItem(heldItem, 1);
        SetMonData(slot, MON_DATA_HELD_ITEM, &none);
    }
}

// Old saves: the treasure ZIGZAGOON moves out of the party (or the PC) into the slot.
void Companion_MigrateFromSave(void)
{
    u32 i, box, pos;
    bool32 moved = FALSE;

    if (!COMPANION_ENABLED)
        return;
    for (i = 0; i < PARTY_SIZE && !Companion_Exists(); i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_IS_TREASURE))
        {
            Companion_Set(mon);
            ZeroMonData(mon);
            moved = TRUE;
        }
    }
    if (moved)
    {
        CompactPartySlots();
        CalculatePlayerPartyCount();
    }
    for (box = 0; box < TOTAL_BOXES_COUNT && !Companion_Exists(); box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT && !Companion_Exists(); pos++)
        {
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) != SPECIES_NONE
             && GetBoxMonDataAt(box, pos, MON_DATA_IS_TREASURE))
            {
                struct Pokemon mon;
                BoxMonToMon(GetBoxedMonPtr(box, pos), &mon);
                Companion_Set(&mon);
                ZeroBoxMonAt(box, pos);
            }
        }
    }
}

// Step-based treasure Pickup: the item goes straight to the BAG. VAR_0x8004 = item, VAR_0x8005 = added to the BAG,
// VAR_0x8006 = the companion is out on the map (V14: the script shows a '!' over it first; never on a missing object).
bool8 Companion_TryFindItemOnStep(enum Item item)
{
    struct ObjectEvent *follower;

    if (item == ITEM_NONE || !Companion_Exists())
        return FALSE;
    follower = GetFollowerObject();
    gSpecialVar_0x8004 = item;
    gSpecialVar_0x8005 = AddBagItem(item, 1);
    gSpecialVar_0x8006 = (follower != NULL && !follower->invisible);
    ScriptContext_SetupScript(EventScript_CompanionFoundItem);
    return TRUE;
}

void Companion_BufferName(void)
{
    struct Pokemon *mon = Companion_GetMon();

    if (mon == NULL)
        StringCopy(gStringVar1, GetSpeciesName(SPECIES_ZIGZAGOON));
    else
        GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
}

static void CB2_CompanionNicknameDone(void)
{
    struct Pokemon *mon = Companion_GetMon();

    if (mon != NULL)
        SetMonData(mon, MON_DATA_NICKNAME, gStringVar2);
    CB2_ReturnToFieldContinueScriptPlayMapMusic();
}

void Companion_Nickname(void)
{
    struct Pokemon *mon = Companion_GetMon();

    if (mon == NULL)
    {
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        return;
    }
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar3);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar2);
    DoNamingScreen(NAMING_SCREEN_NICKNAME, gStringVar2, GetMonData(mon, MON_DATA_SPECIES), GetMonGender(mon),
                   GetMonData(mon, MON_DATA_PERSONALITY), CB2_CompanionNicknameDone);
}
