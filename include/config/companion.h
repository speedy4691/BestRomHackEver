#ifndef GUARD_CONFIG_COMPANION_H
#define GUARD_CONFIG_COMPANION_H

// BestRomHackEver Feature Plan Core #66: the treasure ZIGZAGOON lives in its own COMPANION slot (src/companion.c),
// outside the 6-POKeMON party. It never battles, doesn't count for whiteouts or gym gates, finds items by steps
// (they go straight to the BAG), shows on the party screen as a small icon in the first slot (LEFT on that slot
// selects it; A opens its summary) and takes one share in EXP SHARE PARTY mode, which goes to the EXP EXTRACTOR.
#define COMPANION_ENABLED             TRUE

// With followers on (OW_FOLLOWERS_ENABLED in config/overworld.h), only the companion follows the player; with
// no companion, nothing follows. FALSE = the expansion's normal follower (the first POKeMON able to battle).
#define OW_FOLLOWERS_COMPANION_ONLY   TRUE

#endif // GUARD_CONFIG_COMPANION_H
