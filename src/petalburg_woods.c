// BestRomHackEver: PETALBURG WOODS after CELEBI was taken (Scenes PETALBURG_WOODS_02 to _05).
// - The sick forest (settings in include/config/petalburg_woods.h): perpetual dusk tint (UpdateTimeOfDay in
//   src/overworld.c asks SickForest_IsAlwaysDusk) and wild POKéMON starting below full HP (wild_encounter.c).
// - Script helpers (callnative) for the SLAKOTH statue and the MAGMA grunt scene.
#include "global.h"
#include "battle.h"
#include "random.h"
#include "red_eyed.h"
#include "string_util.h"
#include "test_runner.h"
#include "constants/characters.h"
#include "event_data.h"
#include "petalburg_woods.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "config/petalburg_woods.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "data/route104_sickness.h"
#include "constants/maps.h"
#include "constants/party_menu.h"

static bool32 IsInPetalburgWoods(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_PETALBURG_WOODS)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_PETALBURG_WOODS);
}

// Playtest 2026-12-04 #4: the WOODS' ashen grass (its own grey copies of tall grass, metatiles 0x218-0x21A) has no
// wild encounters; only the normal-coloured grass does. The grass still rustles as usual.
#define METATILE_ASHEN_GRASS_FIRST 0x218
#define METATILE_ASHEN_GRASS_LAST  0x21A

bool32 PetalburgWoods_IsPlayerOnAshenGrass(void)
{
    s16 x, y;
    u32 metatileId;

    if (!IsInPetalburgWoods())
        return FALSE;
    PlayerGetDestCoords(&x, &y);
    metatileId = MapGridGetMetatileIdAt(x, y);
    return metatileId >= METATILE_ASHEN_GRASS_FIRST && metatileId <= METATILE_ASHEN_GRASS_LAST;
}

bool32 SickForest_IsAlwaysDusk(void)
{
    return SICK_FOREST_ALWAYS_DUSK && IsInPetalburgWoods();
}

// Called for each wild POKéMON made by a random encounter (grass, fishing). Scripted ones (the red-eyed
// BRELOOM) don't come through here.
void SickForest_ApplyWildHp(struct Pokemon *mon)
{
    u32 hp;

    // Restoring the CELEBI statue stops the HP loss and confusion (the ashen look and the dusk stay).
    if (SICK_FOREST_WILD_HP_PERCENT >= 100 || !IsInPetalburgWoods() || FlagGet(FLAG_CELEBI_STATUE_RESTORED))
        return;
    hp = GetMonData(mon, MON_DATA_MAX_HP) * SICK_FOREST_WILD_HP_PERCENT / 100;
    if (hp == 0)
        hp = 1;
    SetMonData(mon, MON_DATA_HP, &hp);
}

// VAR_0x8004 = species. VAR_RESULT = how many of it are in the party (eggs don't count).
void PetalburgWoods_CountPartySpecies(struct ScriptContext *ctx)
{
    u32 i, count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG) == gSpecialVar_0x8004)
            count++;
    }
    gSpecialVar_Result = count;
}

// After ChoosePartyMon: VAR_0x8004 = chosen slot, VAR_0x8005 = species the statue wants.
// VAR_RESULT: 0 = OK to take it, 1 = cancelled or not that species, 2 = it's the player's last POKéMON.
void PetalburgWoods_CheckDonation(struct ScriptContext *ctx)
{
    u32 slot = gSpecialVar_0x8004;

    if (slot >= PARTY_SIZE
     || GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_SPECIES_OR_EGG) != gSpecialVar_0x8005)
        gSpecialVar_Result = 1;
    else if (CalculatePlayerPartyCount() <= 1)
        gSpecialVar_Result = 2;
    else
        gSpecialVar_Result = 0;
}

// The donated POKéMON is gone for good: clear its slot and close the gap in the party.
void PetalburgWoods_RemoveChosenMon(struct ScriptContext *ctx)
{
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    ZeroMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004]);
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// PETALBURG_WOODS_05: the DEVON WORKER is carrying CELEBI, so the POKéDEX quietly marks it as seen.
void PetalburgWoods_SetCelebiSeen(struct ScriptContext *ctx)
{
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_CELEBI), FLAG_SET_SEEN);
}

// PETALBURG_WOODS_03 (playtest 2026-12-04): wild POKeMON in the WOODS start the battle confused. Called once before
// the first turn (battle_main.c). Not for the red-eyed BRELOOM (a scripted story battle) or trainer battles.
void SickForest_TryConfuseWildMons(void)
{
    enum BattlerId battler;

    if (!SICK_FOREST_WILD_CONFUSED || !IsInPetalburgWoods() || FlagGet(FLAG_CELEBI_STATUE_RESTORED))
        return;
#if TESTING
    if (gTestRunnerEnabled)
        return;
#endif
    if (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_SAFARI))
        return;
    if (IsRedEyedWildBattle())
        return;
    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (!IsOnPlayerSide(battler) && IsBattlerAlive(battler))
            gBattleMons[battler].volatiles.confusionTimer = RandomUniform(RNG_CONFUSION_TURNS, 2, B_CONFUSION_TURNS);
    }
}

// Core #56: STR_VAR_1 = the lead POKeMON's nickname (first party member that isn't an EGG); the one that headbutts.
void Headbutt_BufferLeadMonName(struct ScriptContext *ctx)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG))
        {
            GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
            StringGet_Nickname(gStringVar1);
            return;
        }
    }
    gStringVar1[0] = EOS;
}

// Scenes ROUTE104_SICK_EDGE: swaps the listed ROUTE 104 tiles for their ashen copies (Route104_OnLoad, once the
// player has been in the sick WOODS). Collision is kept from the map.
void Route104_ApplySickness(struct ScriptContext *ctx)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRoute104AshenTiles); i++)
    {
        s32 x = sRoute104AshenTiles[i].x + MAP_OFFSET, y = sRoute104AshenTiles[i].y + MAP_OFFSET;
        MapGridSetMetatileIdAt(x, y, sRoute104AshenTiles[i].metatileId | PACK_COLLISION(MapGridGetCollisionAt(x, y)));
    }
}
