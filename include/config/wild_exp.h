#ifndef GUARD_CONFIG_WILD_EXP_H
#define GUARD_CONFIG_WILD_EXP_H

// BestRomHackEver Feature Plan Core #67: every wild battle (red-eyed wild POKéMON included) gives more EXP, both for
// defeating and for catching. Trainer battles are unchanged. It multiplies with the catch EXP multipliers
// (config/catch_exp.h), the traded-POKéMON boost and the LUCKY EGG; the EXP SHARE splits the boosted total, and EXP
// over the level cap goes to the EXP BANK as usual.
// 100 in the test build (make check): expansion's EXP tests expect the vanilla amounts.
#define WILD_EXP_BOOST_PERCENT (TESTING ? 100 : 150)

#endif // GUARD_CONFIG_WILD_EXP_H
