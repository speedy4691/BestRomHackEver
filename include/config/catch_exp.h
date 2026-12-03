#ifndef GUARD_CONFIG_CATCH_EXP_H
#define GUARD_CONFIG_CATCH_EXP_H

// BestRomHackEver Feature Plan Core #52: multipliers on the EXP for catching a POKéMON (B_EXP_CATCH).
// The two multipliers are applied together, e.g. a rare species you already own: 200% x 50% = 100%.
// Level caps still apply as usual.

#define CATCH_EXP_MODIFIERS              TRUE  // FALSE = catch EXP is unchanged (vanilla expansion).

// Species already marked as caught in the POKéDEX before this catch.
#define CATCH_EXP_ALREADY_CAUGHT_PERCENT 50

// Rarity, from the encounter-table slot the wild POKéMON came from (its slot %).
// Gifts, scripted/static battles and anything not rolled from a table count as "uncommon" (100%).
#define CATCH_EXP_COMMON_MIN_RATE        20    // slot % at or above this: common
#define CATCH_EXP_UNCOMMON_MIN_RATE      10    // ...at or above this: uncommon
#define CATCH_EXP_RARE_MIN_RATE          5     // ...at or above this: rare; below it: very rare
#define CATCH_EXP_COMMON_PERCENT         50
#define CATCH_EXP_UNCOMMON_PERCENT       100
#define CATCH_EXP_RARE_PERCENT           150
#define CATCH_EXP_VERY_RARE_PERCENT      200

#endif // GUARD_CONFIG_CATCH_EXP_H
