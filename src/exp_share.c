// BestRomHackEver Feature Plan Core #44: the two-mode EXP. SHARE.
// Settings: include/config/exp_share.h. Mode and pick live in VAR_EXP_SHARE_MODE / VAR_EXP_SHARE_PICK_LO/HI.
// The battle side (Cmd_getexp in src/battle_script_commands.c) calls ExpShare_Prepare once per fainted
// opponent, then ExpShare_GetReward for each party slot. The BAG side is in src/item_use.c (cycling the mode)
// and src/party_menu.c (picking the SINGLE POKéMON).
#include "global.h"
#include "exp_share.h"
#include "battle.h"
#include "battle_controllers.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "caps.h"
#include "config/exp_share.h"
#include "constants/items.h"

// Set by ExpShare_Prepare for the EXP being handed out right now.
static EWRAM_DATA bool8 sActive = FALSE;
static EWRAM_DATA u8 sShareBits = 0;   // party slots (not sent in) that get a share
static EWRAM_DATA u8 sPickSlot = 0;    // SINGLE mode: the pick's party slot

static const u8 sText_DescOff[] = _("Mode: OFF.\nUse it to share EXP\nwith your team.");
static const u8 sText_DescParty[] = _("Mode: PARTY.\nThe whole team shares\nthe EXP.");
static const u8 sText_DescSingle[] = _("Mode: SINGLE.\nOne chosen POKéMON\nshares the EXP.");

u32 ExpShare_GetMode(void)
{
    if (!EXP_SHARE_TWO_MODES || !CheckBagHasItem(ITEM_EXP_SHARE, 1))
        return EXP_SHARE_MODE_OFF;
    return VarGet(VAR_EXP_SHARE_MODE);
}

void ExpShare_SetPick(struct Pokemon *mon)
{
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);

    VarSet(VAR_EXP_SHARE_PICK_LO, personality & 0xFFFF);
    VarSet(VAR_EXP_SHARE_PICK_HI, personality >> 16);
}

const u8 *ExpShare_GetDescription(void)
{
    switch (VarGet(VAR_EXP_SHARE_MODE))
    {
    case EXP_SHARE_MODE_PARTY:
        return sText_DescParty;
    case EXP_SHARE_MODE_SINGLE:
        return sText_DescSingle;
    default:
        return sText_DescOff;
    }
}

// The SINGLE pick is remembered by personality, so it survives reordering the party or a trip to the PC.
static u32 GetPickSlot(void)
{
    u32 personality = VarGet(VAR_EXP_SHARE_PICK_LO) | (VarGet(VAR_EXP_SHARE_PICK_HI) << 16);
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
         && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY) == personality)
            return i;
    }
    return PARTY_SIZE;
}

// Can this party slot take a share? Only POKéMON that can still gain EXP: not EGGs or fainted ones, not the
// treasure ZIGZAGOON (never gains EXP) and not one already at the level cap, so none of them soaks up a share.
static bool32 CanTakeShare(u32 partyId)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][partyId];
    u32 level;

    if (!IsValidForBattle(mon) || GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_IS_TREASURE))
        return FALSE;
    level = GetMonData(mon, MON_DATA_LEVEL);
    return level < MAX_LEVEL && level < GetCurrentLevelCap();
}

// Returns TRUE if the two-mode EXP. SHARE changes this EXP. *shareBits = slots that weren't sent in but get EXP.
bool32 ExpShare_Prepare(u32 sentInBits, u32 *shareBits)
{
    u32 i;

    sActive = FALSE;
    sShareBits = 0;
    *shareBits = 0;
    if (sentInBits == 0)
        return FALSE;

    switch (ExpShare_GetMode())
    {
    case EXP_SHARE_MODE_PARTY:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (!(sentInBits & (1u << i)) && CanTakeShare(i))
                sShareBits |= 1u << i;
        }
        if (sShareBits == 0)
            return FALSE; // nobody can take the share: normal EXP, so the battler keeps 100%
        break;
    case EXP_SHARE_MODE_SINGLE:
        sPickSlot = GetPickSlot();
        if (sPickSlot >= PARTY_SIZE || !CanTakeShare(sPickSlot))
            return FALSE; // the pick can't take it: it gets nothing, the battler keeps 100%
        if (!(sentInBits & (1u << sPickSlot)))
            sShareBits = 1u << sPickSlot;
        break;
    default:
        return FALSE;
    }

    sActive = TRUE;
    *shareBits = sShareBits;
    return TRUE;
}

bool32 ExpShare_IsActive(void)
{
    return sActive;
}

// EXP for one party slot (before level caps and the usual multipliers), when ExpShare_Prepare returned TRUE.
u32 ExpShare_GetReward(u32 partyId, u32 totalExp, u32 sentInBits)
{
    u32 reward = 0;
    u32 shared = totalExp * EXP_SHARE_SHARED_PERCENT / 100;

    if (sentInBits & (1u << partyId))
        reward += totalExp * EXP_SHARE_BATTLER_PERCENT / 100;

    if (VarGet(VAR_EXP_SHARE_MODE) == EXP_SHARE_MODE_SINGLE)
    {
        if (partyId == sPickSlot)
            reward += shared;
    }
    else if (sShareBits & (1u << partyId))
    {
        u32 count = 0, i;

        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (sShareBits & (1u << i))
                count++;
        }
        reward += shared / count;
    }

    if (reward == 0 && totalExp != 0 && ((sentInBits | sShareBits) & (1u << partyId)))
        reward = 1;
    return reward;
}
