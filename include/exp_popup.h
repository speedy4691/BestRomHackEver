#ifndef GUARD_EXP_POPUP_H
#define GUARD_EXP_POPUP_H

// BestRomHackEver Feature Plan Core #68: the EXP pop-up box after each defeated or caught POKéMON (src/exp_popup.c).

void ExpPopup_Reset(void);
void ExpPopup_SetLine(u32 partyId, u32 exp, const u8 *evsBefore); // call after the slot's EVs were given
void ExpPopup_SetBanked(u32 exp);
void ExpPopup_GetEVs(struct Pokemon *mon, u8 *evs); // fills NUM_STATS EVs, in MON_DATA_HP_EV order
bool32 ExpPopup_Update(void); // call every frame until it returns FALSE (the box was shown and closed, or not needed)

#endif // GUARD_EXP_POPUP_H
