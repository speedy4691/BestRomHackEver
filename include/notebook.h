#ifndef GUARD_NOTEBOOK_H
#define GUARD_NOTEBOOK_H

// BestRomHackEver Feature Plan Core #50: the NOTEBOOK key item (CLUES, NATURES, ABILITIES and LIBRARY pages).

void Notebook_Open(void);
void Notebook_RecordCaughtNature(u32 nature);
void Notebook_RecordMonNature(struct Pokemon *mon);
void Notebook_BackfillNatures(void);
bool32 Notebook_IsNatureCaught(u32 nature);
void Notebook_RecordAbility(u32 ability);
bool32 Notebook_IsAbilitySeen(u32 ability);

#endif // GUARD_NOTEBOOK_H
