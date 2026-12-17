// BestRomHackEver Feature Plan Core #50: NOTEBOOK CLUES page.
// One row per clue: the clue shows once its story flag is set, in this order.
// The title is the list entry (keep it short, about 12 characters); the text is shown in the box at the
// bottom of the screen (up to 3 lines of about 30 characters, split with \n).
//
// Example:
//     { FLAG_PHOTOGRAPHED_ROUTE103_WURMPLE, COMPOUND_STRING("Red WURMPLE"), COMPOUND_STRING("It got stronger every turn.\nIt couldn't be caught.") },
//
// Keep the { 0 } row last: it marks the end of the list.
static const struct NotebookClue sNotebookClues[] =
{
    { FLAG_CLUE_RED_EYED_UNCATCHABLE, COMPOUND_STRING("Red glow"), COMPOUND_STRING("Red-glowing POKéMON can't be\ncaught and are unnaturally strong.") },
    { FLAG_CLUE_PETALBURG_RATTATA, COMPOUND_STRING("PETALBURG"), COMPOUND_STRING("A red-glowing POKéMON attacking the\nPETALBURG POKéMON CENTER was\njumping up and down.") },
    { FLAG_CLUE_TREE_OF_LIFE, COMPOUND_STRING("TREE OF LIFE"), COMPOUND_STRING("A red-glowing POKéMON was found\nnext to the TREE OF LIFE just after\nit had been damaged.") },
    { FLAG_CLUE_MAGMA_RED_GLOW, COMPOUND_STRING("TEAM MAGMA"), COMPOUND_STRING("A TEAM MAGMA grunt fought with\nred-glowing POKéMON. They came out\nfrom beside him, not from POKé BALLS.") },
    { FLAG_CLUE_WOODS_WATCHER, COMPOUND_STRING("THE WATCHER"), COMPOUND_STRING("A POKéMON nobody recognized appeared\nfrom the trees after the DEVON worker\nleft, looked at me, then disappeared.") },
    { FLAG_CLUE_RUSTBORO_NINCADA, COMPOUND_STRING("DEVON HQ"), COMPOUND_STRING("A red-glowing NINCADA near the\nDEVON HQ knew moves NINCADA only\nlearn when they're much older.") },
    { FLAG_CLUE_ROUTE116_TRACKS, COMPOUND_STRING("HYPER TRAIN"), COMPOUND_STRING("Red-glowing POKéMON are attacking\nthe hyper train tracks.") },
    { 0 },
};
