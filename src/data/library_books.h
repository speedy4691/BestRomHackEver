// Generated from the content sheet's Library tab (scratch tool lib_gen.py). RUSTBORO_13.
// Text: \n and \l (scroll) inside a box, \p between boxes; {STR_VAR_1} = current level cap (LEVEL CAPS).
static const struct LibraryBook sLibraryBooks[LIBRARY_BOOK_COUNT] =
{
    [LIBRARY_BOOK_CAPS] =
    {
        .listName = COMPOUND_STRING("LEVEL CAPS"),
        .title = COMPOUND_STRING("LEVEL CAPS"),
        .text = COMPOUND_STRING("LEVEL CAPS\pEvery TRAINER's POKéMON can only grow\nso strong before earning a license.\pEach sanctioned GYM win raises the cap.\pRight now your POKéMON can grow up to\nLv. {STR_VAR_1}.\pThe ELITE FOUR set these rules so no\none trains recklessly outside the GYM\lsystem."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_DEX] =
    {
        .listName = COMPOUND_STRING("POKéDEX RESEARCH"),
        .title = COMPOUND_STRING("POKéDEX RESEARCH"),
        .text = COMPOUND_STRING("POKéDEX RESEARCH\pA TRAINER who only trains isn't a\nTRAINER at all.\pMany professors require students to\ncatch a number of different POKéMON\lbefore taking on a GYM.\pOnly catching counts. Seeing a POKéMON\nisn't the same as studying it."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_NATURES_IVS] =
    {
        .listName = COMPOUND_STRING("NATURES AND IVs"),
        .title = COMPOUND_STRING("NATURES AND IVs"),
        .text = COMPOUND_STRING("NATURES AND IVs\pEvery POKéMON has a nature. It raises\none stat and lowers another.\pEvery POKéMON is also born with hidden\npotential in each stat, from 0 to 31.\lThese are its IVs, and they never\lchange.\pA good picture of a POKéMON can show\nyou both."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_EVS] =
    {
        .listName = COMPOUND_STRING("EVs"),
        .title = COMPOUND_STRING("EVs"),
        .text = COMPOUND_STRING("EVs\pEvery POKéMON you beat leaves\nsomething behind. These are called EVs.\pBeat a fast POKéMON, and yours gets a\nlittle faster. Each POKéMON gives EVs in\lthe stat it's best known for.\pA single stat can hold up to 252 EVs,\nand a POKéMON can hold 510 EVs in total,\lacross all its stats.\pOnce it hits 510, it can't learn any\nmore, so choose carefully which stats\lto train.\pEvery 4 EVs in a stat adds 1 point to\nthat stat at Lv. 100 (a little less at\llower levels).\pTwo POKéMON at the same level can be\nvery different, depending on who\lthey've battled."),
        .unlockFlag = FLAG_UNLOCKED_EV_VIEW,
    },
    [LIBRARY_BOOK_CAMERA] =
    {
        .listName = COMPOUND_STRING("PHOTOGRAPHY"),
        .title = COMPOUND_STRING("PHOTOGRAPHY"),
        .text = COMPOUND_STRING("PHOTOGRAPHY\pBefore the PC, researchers studied\nPOKéMON with a CAMERA.\pIn battle, press L to bring it up. You\nget 3 shots per battle.\pKeep the POKéMON centered, big in the\nframe, and mid-move for the best\lpicture.\pThe flash startles them, so expect a\nnasty hit right after.\pOnce you've photographed a POKéMON,\nyou'll learn more about every one of\lthat kind you meet."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_PHOTO_GRADES] =
    {
        .listName = COMPOUND_STRING("GREAT PICTURES"),
        .title = COMPOUND_STRING("PHOTOGRAPHY: WHAT A GREAT PICTURE DOES"),
        .text = COMPOUND_STRING("PHOTOGRAPHY: WHAT A GREAT PICTURE\nDOES\pEvery picture is scored out of 100: up\nto 40 for keeping the POKéMON\lcentered, 40 for how big it is in the\lframe, and 20 for catching a good pose.\pAny picture earns PHOTOGRAPHED. 60 or\nmore earns GOOD. 85 or more earns\lAMAZING. A worse picture never lowers a\lgrade.\pPHOTOGRAPHED: press SELECT in battle\nto see that kind's nature and ability,\land it's 1.25x easier to catch.\pGOOD: you'll also see its IVs. And if a\nwild one's nature would lower its best\lstat, nature gets a second roll. It's\l1.5x easier to catch.\pAMAZING: every wild one of that kind\nrolls each IV twice and keeps the\lhigher one. The average IV goes from\labout 15 to about 21. It's 2x easier to\lcatch.\pThese boosts happen the moment the\nPOKéMON appears, so what you see is\lwhat you catch."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_TIME] =
    {
        .listName = COMPOUND_STRING("TIME AND WEATHER"),
        .title = COMPOUND_STRING("TIME, WEATHER AND ENCOUNTERS"),
        .text = COMPOUND_STRING("TIME, WEATHER AND ENCOUNTERS\pDifferent POKéMON come out during the\nday and at night.\pSome only show up under a full moon.\pRain, storms and sunshine change what\nyou'll find, too.\pIf you can't find a POKéMON, try again\nat a different time."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_ENCOUNTERS_101] =
    {
        .listName = COMPOUND_STRING("WILD ENCOUNTERS"),
        .title = COMPOUND_STRING("WILD ENCOUNTERS: A FIELD STUDY OF ROUTE\n101"),
        .text = COMPOUND_STRING("WILD ENCOUNTERS: A FIELD STUDY OF\nROUTE 101\pby PROF. BIRCH\pEvery patch of tall grass has 12 slots,\nand each slot has its own chance of\lturning up:\p12, 12, 10, 10, 10, 10, 8, 8, 6, 6, 4 and 4\npercent.\pOne POKéMON can fill more than one slot,\nand its chances add up.\pOn ROUTE 101 during the day: POOCHYENA\n20%, ZIGZAGOON 16%, PIDGEY 16%,\lRATTATA 16%, SENTRET 16%, CATERPIE 8%,\lWEEDLE 8%.\pThe rarest POKéMON on a route usually\nsit in the 4% slots.\pMany routes switch to a different set\nof POKéMON at night, from 6 in the\levening until 6 in the morning.\pIf you can't find what you're looking\nfor, patience is your best tool. - PROF.\lBIRCH"),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_TRADE] =
    {
        .listName = COMPOUND_STRING("NO TRADING"),
        .title = COMPOUND_STRING("NO TRADING REQUIRED"),
        .text = COMPOUND_STRING("NO TRADING REQUIRED\pIn HOENN, no POKéMON needs to be\ntraded to evolve.\pKADABRA, MACHOKE, GRAVELER and\nHAUNTER evolve by leveling up instead.\pPOLIWHIRL and SLOWPOKE (KING'S ROCK),\nONIX and SCYTHER (METAL COAT), SEADRA\l(DRAGON SCALE), PORYGON (UP-GRADE) and\lCLAMPERL (DEEP SEA TOOTH or SCALE)\levolve when you use the item on them."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_REBATTLE] =
    {
        .listName = COMPOUND_STRING("REBATTLING"),
        .title = COMPOUND_STRING("REBATTLING TRAINERS"),
        .text = COMPOUND_STRING("REBATTLING TRAINERS\pTalk to any TRAINER you've already\nbeaten to battle them again.\pThey'll use the same team, and your\nPOKéMON get full EXP (up to the level\lcap).\pA rebattle only pays 10% of the original\nprize money.\pGYM LEADERS, the ELITE FOUR and your\nrivals can't be rebattled."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_PHYS_SPEC] =
    {
        .listName = COMPOUND_STRING("PHYSICAL/SPECIAL"),
        .title = COMPOUND_STRING("PHYSICAL vs SPECIAL"),
        .text = COMPOUND_STRING("PHYSICAL vs SPECIAL\pEvery damaging move is either PHYSICAL\nor SPECIAL, no matter its type.\pPHYSICAL moves use ATTACK and are\nblocked by DEFENSE. SPECIAL moves use\lSP. ATK and are blocked by SP. DEF.\pCheck a move's category on the SUMMARY\nscreen. A POKéMON with high ATTACK\lwants physical moves.\pWhen a POKéMON uses a move that\nmatches its own type, the move gets\l1.5x stronger. TRAINERS call this STAB."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_CATCHING] =
    {
        .listName = COMPOUND_STRING("CATCHING 101"),
        .title = COMPOUND_STRING("CATCHING 101"),
        .text = COMPOUND_STRING("CATCHING 101\pThe weaker a wild POKéMON is, the easier\nit is to catch. Bring its HP down without\lknocking it out.\pSleep and freeze help the most: 2.5x\neasier to catch. Paralysis, poison and\lburn make it 1.5x easier.\pA GREAT BALL is 1.5x as good as a POKé\nBALL, and an ULTRA BALL is 2x. A\lsleeping POKéMON is easier to catch\lwith a POKé BALL than an awake one with\lan ULTRA BALL!\pA good picture makes a POKéMON's whole\nspecies easier to catch.\pYou can't catch a wild POKéMON above\nyour level cap.\pAnd POKéMON glowing red can't be caught\nat all."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_TRAINER_BATTLES] =
    {
        .listName = COMPOUND_STRING("TRAINER BATTLES"),
        .title = COMPOUND_STRING("TRAINER BATTLE RULES"),
        .text = COMPOUND_STRING("TRAINER BATTLE RULES\pIn a battle against another TRAINER,\nneither side can use items from the BAG.\pHeld items, like BERRIES, still work.\pWhen one of your POKéMON faints, you\ndon't get a free switch. You send out\lyour next POKéMON without seeing the\lfoe's first.\pIn wild battles, you can use items as\nnormal."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_HEADBUTT] =
    {
        .listName = COMPOUND_STRING("HEADBUTT TREES"),
        .title = COMPOUND_STRING("HEADBUTT TREES"),
        .text = COMPOUND_STRING("HEADBUTT TREES\pSome trees look a little different from\nthe rest. Those are HEADBUTT trees.\pFace one and press A, and your lead\nPOKéMON will headbutt it.\pMost of the time a wild POKéMON falls\nout. Sometimes there's nothing.\pThe POKéMON that live in trees are\ndifferent from the ones in the grass,\lso headbutting is the only way to find\lsome of them.\pYou can headbutt the same tree as many\ntimes as you like. No special move is\lneeded."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_LEGENDS] =
    {
        .listName = COMPOUND_STRING("LEGENDARIES"),
        .title = COMPOUND_STRING("THE LEGENDARY POKéMON"),
        .text = COMPOUND_STRING("THE LEGENDARY POKéMON\pLong ago, HOENN's people believed each\nlegendary POKéMON kept part of the\lworld in balance.\pCELEBI the forest, KYOGRE the sea,\nGROUDON the land, RAYQUAZA the sky.\pZAPDOS thunder, ARTICUNO winter,\nMOLTRES fire, LUGIA storms, HO-OH\lrebirth.\pAnd MEW, the most mysterious of all.\pSome say the world falls out of balance\nif any one of them is taken."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_CELEBI] =
    {
        .listName = COMPOUND_STRING("CELEBI"),
        .title = COMPOUND_STRING("CELEBI AND PETALBURG WOODS"),
        .text = COMPOUND_STRING("CELEBI AND PETALBURG WOODS\pCELEBI is the guardian of PETALBURG\nWOODS.\pThe people of PETALBURG built a shrine\nto it deep in the forest.\pIt's said that as long as CELEBI\nwatches over the woods, the land stays\lfertile and the trees bear fruit."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_E4] =
    {
        .listName = COMPOUND_STRING("THE ELITE FOUR"),
        .title = COMPOUND_STRING("THE ELITE FOUR"),
        .text = COMPOUND_STRING("THE ELITE FOUR\pThe ELITE FOUR and the CHAMPION are\nthe strongest TRAINERS in HOENN, and\lthey govern it.\pThey set the level caps, sanction every\nGYM, and enforce the law.\pTheir oldest law: legendary POKéMON are\nnot to be caught."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_PC] =
    {
        .listName = COMPOUND_STRING("BILL'S PC"),
        .title = COMPOUND_STRING("BILL'S PC AND RARE CANDY"),
        .text = COMPOUND_STRING("BILL'S PC AND RARE CANDY\pBILL's PC lets every TRAINER store\nPOKéMON for free.\pIn return, stored POKéMON give up the\nEXP they've built up toward their next\llevel.\pDEVON CORP turns that EXP into RARE\nCANDIES.\pMost TRAINERS call it the best deal in\nHOENN."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_MOON] =
    {
        .listName = COMPOUND_STRING("MOON PHASES"),
        .title = COMPOUND_STRING("THE MOON AND ITS PHASES"),
        .text = COMPOUND_STRING("THE MOON AND ITS PHASES\pThe moon doesn't make its own light. We\nonly see the half the sun lights up.\pHow much of that half we see depends on\nwhere the moon is in its orbit around\lthe earth.\pWhen the moon is between the earth and\nthe sun, its lit side faces away from\lus: a NEW MOON.\pWhen the earth is between the sun and\nthe moon, we see the whole lit side: a\lFULL MOON.\pWhen the moon is a quarter of the way\naround, at a right angle, we see half:\la FIRST or LAST QUARTER.\pIn between, we see a CRESCENT (less\nthan half) or GIBBOUS (more than half).\pThe moon goes around the earth about\nonce a month, so the phase changes a\llittle every night.\pYour START menu shows tonight's phase."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_PICKUP] =
    {
        .listName = COMPOUND_STRING("PICKUP"),
        .title = COMPOUND_STRING("THE PICKUP NOSE"),
        .text = COMPOUND_STRING("THE PICKUP NOSE\pSome POKéMON, like a ZIGZAGOON with the\nPICKUP ability, sniff out items as you\ltravel.\pEvery 10 steps, it has a small chance of\nfinding something.\pRegular items: about 1 every 1,000\nsteps while walking, or 1 every 2,000\lsteps while running.\pType-boosting items (they power up one\ntype of move) are rarer: about 1 every\l2,500 steps walking. They only turn up\lin certain places and weather.\pWalking doubles your chances, because\nit has time to sniff around.\pIt won't find anything while you're on a\nbike.\pAnything it finds goes straight into\nyour BAG. If that pocket is full, the\litem is lost."),
        .unlockFlag = 0,
    },
    [LIBRARY_BOOK_TIDES] =
    {
        .listName = COMPOUND_STRING("TIDES"),
        .title = COMPOUND_STRING("TIDES"),
        .text = COMPOUND_STRING("TIDES\pThe sea rises and falls twice a day.\nThese are the tides.\pThe moon's pull moves the water. As the\nearth turns, each beach passes through\lthe high water twice a day.\pHigh and low tide come about 50 minutes\nlater each day, because the moon keeps\lmoving along its orbit.\pAt NEW and FULL moon, the sun and moon\npull in a line. Tides are strongest:\lSPRING TIDES (nothing to do with the\lseason).\pAt the quarter moons, they pull at right\nangles. Tides are weakest: NEAP TIDES.\pSome POKéMON only come out onto the\nsand at low tide.$"),
        .unlockFlag = 0,
    },
};
