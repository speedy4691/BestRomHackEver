#ifndef GUARD_EXP_SHARE_H
#define GUARD_EXP_SHARE_H

// BestRomHackEver Feature Plan Core #44: the two-mode EXP. SHARE (include/config/exp_share.h).

#include "task.h"

u32 ExpShare_GetMode(void);
void ExpShare_SetPick(struct Pokemon *mon);
const u8 *ExpShare_GetDescription(void);
bool32 ExpShare_Prepare(u32 sentInBits, u32 *shareBits);
u32 ExpShare_GetReward(u32 partyId, u32 totalExp, u32 sentInBits);
bool32 ExpShare_IsActive(void);
u32 ExpShare_GetCompanionShare(u32 totalExp); // Core #66: banked in the EXP EXTRACTOR
void ItemUseCB_ExpSharePick(u8 taskId, TaskFunc task); // src/party_menu.c

#endif // GUARD_EXP_SHARE_H
