#ifndef GUARD_NOTEBOOK_H
#define GUARD_NOTEBOOK_H

// BestRomHackEver Feature Plan Core #50: the NOTEBOOK key item (CLUES and NATURES pages).

void Notebook_Open(void);
void Notebook_RecordCaughtNature(u32 nature);
void Notebook_RecordMonNature(struct Pokemon *mon);
void Notebook_BackfillNatures(void);
bool32 Notebook_IsNatureCaught(u32 nature);

#endif // GUARD_NOTEBOOK_H
