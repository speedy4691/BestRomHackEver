#ifndef GUARD_PETALBURG_WOODS_H
#define GUARD_PETALBURG_WOODS_H

struct ScriptContext;

bool32 SickForest_IsAlwaysDusk(void);
bool32 PetalburgWoods_IsPlayerOnAshenGrass(void);
void SickForest_ApplyWildHp(struct Pokemon *mon);
void PetalburgWoods_CountPartySpecies(struct ScriptContext *ctx);
void PetalburgWoods_CheckDonation(struct ScriptContext *ctx);
void PetalburgWoods_RemoveChosenMon(struct ScriptContext *ctx);
void PetalburgWoods_SetCelebiSeen(struct ScriptContext *ctx);
void Route104_ApplySickness(struct ScriptContext *ctx);

void SickForest_TryConfuseWildMons(void);
void Headbutt_BufferLeadMonName(struct ScriptContext *ctx);

#endif // GUARD_PETALBURG_WOODS_H
