#ifndef GUARD_EXP_EXTRACTOR_H
#define GUARD_EXP_EXTRACTOR_H

// BestRomHackEver Feature Plan Core #62: the EXP EXTRACTOR (src/exp_extractor.c).

bool32 ExpExtractor_IsOwned(void);
u32 ExpExtractor_GetBank(void);
void ExpExtractor_SetBank(u32 exp);

// Battle side: EXP that couldn't be given for one defeated or caught POKéMON.
void ExpExtractor_ResetPending(void);
void ExpExtractor_AddPending(u32 exp);
u32 ExpExtractor_BankPending(void); // moves the pending EXP into the bank; returns how much (0 if not owned)

// Party side: how much EXP this POKéMON can still take before the level cap (0 = can't take any).
u32 ExpExtractor_GetRoomBeforeCap(struct Pokemon *mon);

#endif // GUARD_EXP_EXTRACTOR_H
