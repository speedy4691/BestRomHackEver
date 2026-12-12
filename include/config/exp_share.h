#ifndef GUARD_CONFIG_EXP_SHARE_H
#define GUARD_CONFIG_EXP_SHARE_H

// BestRomHackEver Feature Plan Core #44: the two-mode EXP. SHARE (a KEY ITEM, not held).
// Using it from the BAG cycles PARTY -> SINGLE -> OFF (VAR_EXP_SHARE_MODE).
//  - PARTY:  each POKéMON that battled keeps EXP_SHARE_BATTLER_PERCENT of its EXP; EXP_SHARE_SHARED_PERCENT is
//            split evenly across the rest of the party.
//  - SINGLE: each POKéMON that battled keeps EXP_SHARE_BATTLER_PERCENT; the picked POKéMON gets
//            EXP_SHARE_SHARED_PERCENT on top (so if the pick battled alone it gets both, i.e. 100%).
//  - OFF:    normal EXP.
// Catch EXP is shared the same way. Level caps still apply to each POKéMON's share.
// If nobody can take the shared part (PARTY with no other POKéMON able to battle, or a SINGLE pick that has
// fainted, left the party, is an EGG, is at the level cap or is the treasure ZIGZAGOON), the battle gives normal EXP.
// Core #62: in PARTY mode the treasure ZIGZAGOON and POKéMON at the level cap still count in the split; their share
// goes to the EXP EXTRACTOR once the player has it (lost without it).

#define EXP_SHARE_TWO_MODES       TRUE  // FALSE = the expansion's held EXP. SHARE (I_EXP_SHARE_* in config/item.h).
#define EXP_SHARE_BATTLER_PERCENT 50
#define EXP_SHARE_SHARED_PERCENT  50

#endif // GUARD_CONFIG_EXP_SHARE_H
