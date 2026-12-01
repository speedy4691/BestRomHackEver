#ifndef GUARD_CONFIG_POKEDEX_PLUS_HGSS_H
#define GUARD_CONFIG_POKEDEX_PLUS_HGSS_H

#define POKEDEX_PLUS_HGSS                   TRUE  // If TRUE, enables the custom HGSS style Pokedex.
#define HGSS_DECAPPED                       FALSE // If TRUE, uses decapped gfx and strings.
#define HGSS_DARK_MODE                      FALSE // If TRUE, enables dark mode.
#define HGSS_HIDE_UNSEEN_EVOLUTION_NAMES    FALSE // If TRUE, hides evolution mon names.
#define HGSS_HIDE_UNOWNED_EVOLUTION_METHODS FALSE // If TRUE, hides evolution methods.
#define HGSS_SORT_TMS_BY_NUM                FALSE // If TRUE, sorts the TMS in HGSS Dex by TM number, rather than alphabetically.
#define HGSS_SHOW_EGG_MOVES_FOR_EVOS        FALSE // If TRUE, shows Egg Moves for evolved Pokémon too.
#define POKEDEX_NATIONAL_ONLY               TRUE  // BestRomHackEver (Photography row 58): once the National Dex is on, the HOENN mode is gone
                                                  // (no search MODE row); the list page shows NATIONAL counts and the PHOTO count only.

// TRUE when the search screen offers the HOENN / NATIONAL mode choice.
#define POKEDEX_HAS_MODE_CHOICE() (IsNationalPokedexEnabled() && !POKEDEX_NATIONAL_ONLY)

#endif // GUARD_CONFIG_POKEDEX_PLUS_HGSS_H
