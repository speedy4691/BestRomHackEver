#include "global.h"
#include "test/battle.h"
#include "event_data.h"
#include "config/exp_share.h"

// BestRomHackEver Feature Plan Core #44: the two-mode EXP. SHARE never gives a share to the treasure ZIGZAGOON
// (or EGGs, or POKéMON at the level cap: level caps are off in the test build, so that case isn't tested here).
// If nobody can take the share, the battler keeps 100% (normal EXP).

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
    } while (0)

WILD_BATTLE_TEST("Two-mode EXP. SHARE (PARTY): the treasure ZIGZAGOON takes no share")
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
        EXPECT_GT(battlerGain, 0);
        EXPECT_EQ(wynautGain, battlerGain); // 50 / 50: the whole shared half goes to WYNAUT alone
    }
}

WILD_BATTLE_TEST("Two-mode EXP. SHARE (PARTY): with only the treasure ZIGZAGOON left, the battler keeps 100%")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        PLAYER(SPECIES_ZIGZAGOON) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
        SETUP_EXP_SHARE_PARTY_MODE();
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), ExpAtLevel(SPECIES_ZIGZAGOON, 10));
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), ExpAtLevel(SPECIES_WOBBUFFET, 10));
    }
}

#endif // EXP_SHARE_TWO_MODES
