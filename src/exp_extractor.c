// BestRomHackEver Feature Plan Core #62: the EXP EXTRACTOR.
// Once the player has it, EXP that a POKéMON can't take goes into its bank instead of being lost: a POKéMON at the
// level cap (as the battler or as an EXP. SHARE share), whatever goes over the cap, and the treasure ZIGZAGOON's EXP.
// Catch EXP counts too. Cmd_getexp (src/battle_script_commands.c) adds to the pending amount per defeated/caught
// POKéMON, then banks it with one battle message. Using it from the BAG gives the EXP out (src/item_use.c, then
// ItemUseCB_ExpExtractor in src/party_menu.c).
//
// The bank is saved in two event vars (VAR_EXP_EXTRACTOR_LO / _HI) = one 32-bit number, so no new save space.
#include "global.h"
#include "caps.h"
#include "event_data.h"
#include "exp_extractor.h"
#include "item.h"
#include "pokemon.h"
#include "constants/items.h"

static EWRAM_DATA u32 sPendingExp = 0;

bool32 ExpExtractor_IsOwned(void)
{
    return CheckBagHasItem(ITEM_EXP_EXTRACTOR, 1);
}

u32 ExpExtractor_GetBank(void)
{
    return VarGet(VAR_EXP_EXTRACTOR_LO) | ((u32)VarGet(VAR_EXP_EXTRACTOR_HI) << 16);
}

void ExpExtractor_SetBank(u32 exp)
{
    VarSet(VAR_EXP_EXTRACTOR_LO, exp & 0xFFFF);
    VarSet(VAR_EXP_EXTRACTOR_HI, exp >> 16);
}

void ExpExtractor_ResetPending(void)
{
    sPendingExp = 0;
}

void ExpExtractor_AddPending(u32 exp)
{
    if (sPendingExp + exp < sPendingExp)
        sPendingExp = UINT32_MAX;
    else
        sPendingExp += exp;
}

u32 ExpExtractor_BankPending(void)
{
    u32 pending = sPendingExp;
    u32 bank;

    sPendingExp = 0;
    DebugPrintf("EXP EXTRACTOR: %d EXP pending this KO (owned %d)", pending, ExpExtractor_IsOwned());
    if (pending == 0 || !ExpExtractor_IsOwned())
        return 0;
    bank = ExpExtractor_GetBank();
    // No bank limit, but don't wrap around past the biggest number the two vars can hold.
    ExpExtractor_SetBank(bank + pending < bank ? UINT32_MAX : bank + pending);
    return pending;
}

u32 ExpExtractor_GetRoomBeforeCap(struct Pokemon *mon)
{
    u32 level, cap, exp, capExp;
    enum GrowthRate growthRate;

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG)
     || GetMonData(mon, MON_DATA_IS_TREASURE))
        return 0;
    level = GetMonData(mon, MON_DATA_LEVEL);
    cap = GetCurrentLevelCap();
    if (cap > MAX_LEVEL)
        cap = MAX_LEVEL;
    if (level >= cap)
        return 0;
    growthRate = gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate;
    exp = GetMonData(mon, MON_DATA_EXP);
    capExp = gExperienceTables[growthRate][cap];
    return capExp > exp ? capExp - exp : 0;
}
