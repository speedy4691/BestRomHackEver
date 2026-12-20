#include "global.h"
#include "test/battle.h"
#include "event_data.h"
#include "exp_extractor.h"
#include "companion.h"
#include "config/exp_share.h"

// BestRomHackEver Feature Plan Core #44 / #62: the two-mode EXP. SHARE in PARTY mode splits the shared half across
// the whole party (not EGGs or fainted POKéMON), the treasure ZIGZAGOON included. The ZIGZAGOON never gains EXP, so
// its share goes to the EXP EXTRACTOR if the player has it, and is lost otherwise. (Level caps are off in the test
// build, so the "POKéMON at the level cap" case isn't tested here.)

#if EXP_SHARE_TWO_MODES

static u32 ExpAtLevel(enum Species species, u32 level)
{
    return gExperienceTables[gSpeciesInfo[species].growthRate][level];
}

// Slot 1 is the treasure ZIGZAGOON. The runner copies PLAYER_PARTY into the battle party.
#define SETUP_EXP_SHARE_PARTY_MODE()                                      \
    do {                                                                \
        bool8 isTreasure = TRUE;                                        \
        GIVE_PLAYER_ITEM(ITEM_EXP_SHARE, 1);                            \
        VarSet(VAR_EXP_SHARE_MODE, EXP_SHARE_MODE_PARTY);               \
        SetMonData(&PLAYER_PARTY[1], MON_DATA_IS_TREASURE, &isTreasure); \
        ExpExtractor_SetBank(0);                                        \
    } while (0)

WILD_BATTLE_TEST("Two-mode EXP. SHARE (PARTY): the treasure ZIGZAGOON counts in the split but gains no EXP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        PLAYER(SPECIES_ZIGZAGOON) { Level(10); }
        PLAYER(SPECIES_WYNAUT) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
        SETUP_EXP_SHARE_PARTY_MODE();
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 battlerGain = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) - ExpAtLevel(SPECIES_WOBBUFFET, 10);
        u32 wynautGain = GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_EXP) - ExpAtLevel(SPECIES_WYNAUT, 10);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), ExpAtLevel(SPECIES_ZIGZAGOON, 10));
        EXPECT_GT(wynautGain, 0);
        EXPECT_LT(wynautGain, battlerGain); // the shared half is split between WYNAUT and the ZIGZAGOON
        EXPECT_EQ(ExpExtractor_GetBank(), 0); // no EXP EXTRACTOR: the ZIGZAGOON's share is lost
    }
}

WILD_BATTLE_TEST("EXP EXTRACTOR: the treasure ZIGZAGOON's share is banked")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        PLAYER(SPECIES_ZIGZAGOON) { Level(10); }
        PLAYER(SPECIES_WYNAUT) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
        SETUP_EXP_SHARE_PARTY_MODE();
        GIVE_PLAYER_ITEM(ITEM_EXP_EXTRACTOR, 1);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 wynautGain = GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_EXP) - ExpAtLevel(SPECIES_WYNAUT, 10);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), ExpAtLevel(SPECIES_ZIGZAGOON, 10));
        EXPECT_EQ(ExpExtractor_GetBank(), wynautGain); // same level and species stats, so the same share
    }
}

WILD_BATTLE_TEST("EXP EXTRACTOR: the treasure ZIGZAGOON's EXP as the battler is banked")
{
    GIVEN {
        PLAYER(SPECIES_ZIGZAGOON) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
        GIVE_PLAYER_ITEM(ITEM_EXP_EXTRACTOR, 1);
        ExpExtractor_SetBank(0);
        {
            bool8 isTreasure = TRUE;
            SetMonData(&PLAYER_PARTY[0], MON_DATA_IS_TREASURE, &isTreasure);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), ExpAtLevel(SPECIES_ZIGZAGOON, 10));
        EXPECT_GT(ExpExtractor_GetBank(), 0);
    }
}

// Core #69: only the POKéMON that battled gains EVs; EXP SHARE recipients need FLAG_EXP_SHARE_EV_UPGRADE.
// (CATERPIE gives 1 HP EV.)
WILD_BATTLE_TEST("Core #69: EXP SHARE recipients gain EVs only with the EV upgrade", u32 hpEv)
{
    bool32 upgrade;

    PARAMETRIZE { upgrade = FALSE; }
    PARAMETRIZE { upgrade = TRUE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        PLAYER(SPECIES_WYNAUT) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
        GIVE_PLAYER_ITEM(ITEM_EXP_SHARE, 1);
        VarSet(VAR_EXP_SHARE_MODE, EXP_SHARE_MODE_PARTY);
        if (upgrade)
            FlagSet(FLAG_EXP_SHARE_EV_UPGRADE);
        else
            FlagClear(FLAG_EXP_SHARE_EV_UPGRADE);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP);
        if (upgrade)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP_EV), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP_EV), 0);
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), ExpAtLevel(SPECIES_WYNAUT, 10));
        FlagClear(FLAG_EXP_SHARE_EV_UPGRADE);
    }
}

// Playtest V25 (5): why the EXP BANK got 7 while each other party POKeMON got 3. Lv 5 POOCHYENA: 56 * 5 / 5 = 56
// EXP (the test build has no x1.5 wild boost). PARTY mode: the battler's half is 28, the shared half is 28, split into
// 4 shares of 7 (3 party POKeMON + the COMPANION, Core #66 e). The COMPANION's 7 is banked as it is (raw share,
// playtest 2026-12-06). A party POKeMON's 7 goes through the level scaling (Gen 5+ B_SCALED_EXP), like all EXP:
// Lv 15 vs a Lv 5 foe gives 7 * 0.36 = 2, +1 = 3. The battler's 28 scales the same way to 11. Nobody is at a cap.
WILD_BATTLE_TEST("EXP EXTRACTOR: the COMPANION's PARTY share is banked unscaled; party shares are level-scaled")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(15); }
        PLAYER(SPECIES_WYNAUT) { Level(15); }
        PLAYER(SPECIES_WYNAUT) { Level(15); }
        PLAYER(SPECIES_WYNAUT) { Level(15); }
        OPPONENT(SPECIES_POOCHYENA) { Level(5); HP(1); }
        GIVE_PLAYER_ITEM(ITEM_EXP_SHARE, 1);
        GIVE_PLAYER_ITEM(ITEM_EXP_EXTRACTOR, 1);
        VarSet(VAR_EXP_SHARE_MODE, EXP_SHARE_MODE_PARTY);
        ExpExtractor_SetBank(0);
        {
            struct Pokemon companion;
            CreateMon(&companion, SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_PLAYER_ID);
            Companion_Set(&companion);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 i;
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) - ExpAtLevel(SPECIES_WOBBUFFET, 15), 11);
        for (i = 1; i < 4; i++)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_EXP) - ExpAtLevel(SPECIES_WYNAUT, 15), 3);
        EXPECT_EQ(ExpExtractor_GetBank(), 7);
        {
            struct Pokemon empty;
            ZeroMonData(&empty);
            Companion_Set(&empty);
        }
    }
}

#endif // EXP_SHARE_TWO_MODES
