// BestRomHackEver Feature Plan Core #50: the NOTEBOOK key item.
// A small field menu (CLUES / NATURES / ABILITIES / LIBRARY / CLOSE). Each page is a scrolling list with a text
// box at the bottom that describes the highlighted entry.
//  - CLUES: one entry per clue in src/data/notebook_clues.h whose story flag is set.
//  - NATURES: only the natures found so far (V14: the page starts empty, no '???' rows): a POKéMON with that
//    nature has been caught (recorded on every catch, with or without the NOTEBOOK, in naturesCaught).
//  - ABILITIES (PLAYTEST_V13 #8): only the abilities revealed in battle so far (V14: starts empty): its pop-up
//    showed, the SELECT panel showed it, or one of the player's own POKéMON in battle has it (abilitiesSeen).
//  - LIBRARY (RUSTBORO_13): the RUSTBORO LIBRARY books already read; A reads one again.
#include "global.h"
#include "notebook.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "field_message_box.h"
#include "library.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"

struct NotebookClue
{
    u16 flag;
    const u8 *title;
    const u8 *text;
};

#include "data/notebook_clues.h"

enum
{
    NOTEBOOK_MENU_CLUES,
    NOTEBOOK_MENU_NATURES,
    NOTEBOOK_MENU_ABILITIES,
    NOTEBOOK_MENU_LIBRARY,
    NOTEBOOK_MENU_CLOSE,
    NOTEBOOK_MENU_COUNT,
};

#define NOTEBOOK_EMPTY_ID     1000
#define NOTEBOOK_MAX_ITEMS    ABILITIES_COUNT
#define NOTEBOOK_LIST_ROWS    5 // 5 rows so the text box below fits 3 lines
#define NOTEBOOK_ARROW_TAG    0x1300

struct Notebook
{
    struct ListMenuItem items[NOTEBOOK_MAX_ITEMS];
    struct ListMenuItem menuItems[NOTEBOOK_MENU_COUNT];
    u16 scroll;
    u16 row;
    u16 arrowScroll;
    u16 itemCount;
    u8 menuWindowId;
    u8 listWindowId;
    u8 descWindowId;
    u8 listTaskId;
    u8 arrowTaskId;
    u8 page;
};

static EWRAM_DATA struct Notebook *sNotebook = NULL;

static void Task_NotebookMenu(u8 taskId);
static void Task_NotebookPage(u8 taskId);
static void ShowMainMenu(u8 selected);
static void ShowPage(u8 page);
static void ClosePage(void);
static void PrintDescription(const u8 *text);
static void MoveCursor_Page(s32 id, bool8 onInit, struct ListMenu *list);
static void Task_NotebookReadBook(u8 taskId);

static const u8 sText_Clues[] = _("CLUES");
static const u8 sText_Natures[] = _("NATURES");
static const u8 sText_Abilities[] = _("ABILITIES");
static const u8 sText_Library[] = _("LIBRARY");
static const u8 sText_ReadAgain[] = _("\nA: read it again.");
static const u8 sText_Close[] = _("CLOSE");
static const u8 sText_NoClues[] = _("(empty)");
static const u8 sText_NoCluesDesc[] = _("Nothing written here yet.");
static const u8 sText_NoNatures[] = _("Catch a POKéMON to note down\nits nature here.");
static const u8 sText_NoAbilities[] = _("Abilities seen in battle are\nnoted down here.");
static const u8 sText_NoStatChange[] = _("No stat goes up or down.");
static const u8 sText_Raises[] = _("Raises ");
static const u8 sText_Lowers[] = _(".\nLowers ");
static const u8 sText_Period[] = _(".");

static const u8 *const sStatNames[NUM_STATS] =
{
    [STAT_HP]    = COMPOUND_STRING("HP"),
    [STAT_ATK]   = COMPOUND_STRING("ATTACK"),
    [STAT_DEF]   = COMPOUND_STRING("DEFENSE"),
    [STAT_SPEED] = COMPOUND_STRING("SPEED"),
    [STAT_SPATK] = COMPOUND_STRING("SP. ATK"),
    [STAT_SPDEF] = COMPOUND_STRING("SP. DEF"),
};

static const struct ListMenuItem sMainMenuItems[] =
{
    {sText_Clues,   NOTEBOOK_MENU_CLUES},
    {sText_Natures, NOTEBOOK_MENU_NATURES},
    {sText_Abilities, NOTEBOOK_MENU_ABILITIES},
    {sText_Library, NOTEBOOK_MENU_LIBRARY},
    {sText_Close,   NOTEBOOK_MENU_CLOSE},
};

static const struct WindowTemplate sMenuWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 9,
    .height = 10,
    .paletteNum = 15,
    .baseBlock = 0x8,
};

static const struct WindowTemplate sListWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 14, // fits the longest ability names
    .height = NOTEBOOK_LIST_ROWS * 2,
    .paletteNum = 15,
    .baseBlock = 0x40,
};

static const struct WindowTemplate sDescWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 13,
    .width = 28,
    .height = 6, // 3 lines of text
    .paletteNum = 15,
    .baseBlock = 0xD0,
};

static const struct ListMenuTemplate sListTemplate =
{
    .items = NULL,
    .moveCursorFunc = NULL,
    .itemPrintFunc = NULL,
    .totalItems = 0,
    .maxShowed = 0,
    .windowId = 0,
    .header_X = 0,
    .item_X = 8,
    .cursor_X = 0,
    .upText_Y = 1,
    .cursorPal = 2,
    .fillValue = 1,
    .cursorShadowPal = 3,
    .lettersSpacing = 0,
    .itemVerticalPadding = 0,
    .scrollMultiple = LIST_NO_MULTIPLE_SCROLL,
    .fontId = FONT_NORMAL,
    .cursorKind = CURSOR_BLACK_ARROW,
};

void Notebook_RecordCaughtNature(u32 nature)
{
    if (nature < NUM_NATURES)
        gSaveBlock3Ptr->naturesCaught |= 1u << nature;
}

// Core #50 (playtest 2026-12-03): every POKéMON that joins the party or PC counts, not only caught ones.
// Called for gifts (starter, treasure ZIGZAGOON, ...), hatched EGGS and in-game trades. EGGS don't count yet.
void Notebook_RecordMonNature(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG))
        Notebook_RecordCaughtNature(GetNature(mon));
}

// Special, run when BIRCH gives the NOTEBOOK: fill in the natures of everything already in the party and PC.
void Notebook_BackfillNatures(void)
{
    u32 i, j;

    for (i = 0; i < PARTY_SIZE; i++)
        Notebook_RecordMonNature(&gParties[B_TRAINER_PLAYER][i]);
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(i, j);

            if (GetBoxMonData(boxMon, MON_DATA_SPECIES) != SPECIES_NONE && !GetBoxMonData(boxMon, MON_DATA_IS_EGG))
                Notebook_RecordCaughtNature(GetNatureFromPersonality(GetBoxMonData(boxMon, MON_DATA_PERSONALITY)));
        }
    }
}

bool32 Notebook_IsNatureCaught(u32 nature)
{
    return nature < NUM_NATURES && (gSaveBlock3Ptr->naturesCaught & (1u << nature));
}

void Notebook_RecordAbility(u32 ability)
{
    if (ability != ABILITY_NONE && ability < ABILITIES_COUNT)
        gSaveBlock3Ptr->abilitiesSeen[ability / 8] |= 1 << (ability % 8);
}

bool32 Notebook_IsAbilitySeen(u32 ability)
{
    return ability < ABILITIES_COUNT && (gSaveBlock3Ptr->abilitiesSeen[ability / 8] & (1 << (ability % 8)));
}

void Notebook_Open(void)
{
    LockPlayerFieldControls();
    sNotebook = AllocZeroed(sizeof(*sNotebook));
    ShowMainMenu(NOTEBOOK_MENU_CLUES);
    CreateTask(Task_NotebookMenu, 80);
}

static void ShowMainMenu(u8 selected)
{
    struct ListMenuTemplate template = sListTemplate;
    u32 i, count = 0;

    // V15: no LIBRARY page until the player has been inside the RUSTBORO LIBRARY.
    for (i = 0; i < ARRAY_COUNT(sMainMenuItems); i++)
    {
        if (sMainMenuItems[i].id == NOTEBOOK_MENU_LIBRARY && !FlagGet(FLAG_VISITED_RUSTBORO_LIBRARY))
            continue;
        sNotebook->menuItems[count++] = sMainMenuItems[i];
    }

    sNotebook->menuWindowId = AddWindow(&sMenuWindowTemplate);
    DrawStdWindowFrame(sNotebook->menuWindowId, FALSE);
    template.items = sNotebook->menuItems;
    template.totalItems = count;
    template.maxShowed = count;
    template.windowId = sNotebook->menuWindowId;
    sNotebook->listTaskId = ListMenuInit(&template, 0, selected);
    CopyWindowToVram(sNotebook->menuWindowId, COPYWIN_FULL);
}

static void CloseMainMenu(void)
{
    DestroyListMenuTask(sNotebook->listTaskId, &sNotebook->scroll, &sNotebook->row);
    ClearStdWindowAndFrameToTransparent(sNotebook->menuWindowId, TRUE);
    RemoveWindow(sNotebook->menuWindowId);
}

static void Task_NotebookMenu(u8 taskId)
{
    s32 input = ListMenu_ProcessInput(sNotebook->listTaskId);

    if (input == LIST_NOTHING_CHOSEN)
        return;

    PlaySE(SE_SELECT);
    CloseMainMenu();
    if (input == LIST_CANCEL || input == NOTEBOOK_MENU_CLOSE)
    {
        FREE_AND_SET_NULL(sNotebook);
        ScheduleBgCopyTilemapToVram(0);
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
        DestroyTask(taskId);
        return;
    }
    ShowPage(input);
    gTasks[taskId].func = Task_NotebookPage;
}

static void BuildCluesList(void)
{
    u32 i;

    sNotebook->itemCount = 0;
    for (i = 0; sNotebookClues[i].title != NULL && sNotebook->itemCount < NUM_NATURES; i++)
    {
        if (FlagGet(sNotebookClues[i].flag))
        {
            sNotebook->items[sNotebook->itemCount].name = sNotebookClues[i].title;
            sNotebook->items[sNotebook->itemCount].id = i;
            sNotebook->itemCount++;
        }
    }
    if (sNotebook->itemCount == 0)
    {
        sNotebook->items[0].name = sText_NoClues;
        sNotebook->items[0].id = NOTEBOOK_EMPTY_ID;
        sNotebook->itemCount = 1;
    }
}

// A page with nothing found yet shows one '(empty)' row (its description depends on the page).
static void SetEmptyEntryIfNone(void)
{
    if (sNotebook->itemCount == 0)
    {
        sNotebook->items[0].name = sText_NoClues;
        sNotebook->items[0].id = NOTEBOOK_EMPTY_ID;
        sNotebook->itemCount = 1;
    }
}

static void BuildAbilitiesList(void)
{
    u32 i;

    sNotebook->itemCount = 0;
    for (i = 1; i < ABILITIES_COUNT; i++)
    {
        if (Notebook_IsAbilitySeen(i))
        {
            sNotebook->items[sNotebook->itemCount].name = gAbilitiesInfo[i].name;
            sNotebook->items[sNotebook->itemCount].id = i;
            sNotebook->itemCount++;
        }
    }
    SetEmptyEntryIfNone();
}

static void BuildLibraryList(void)
{
    u32 i;

    sNotebook->itemCount = 0;
    for (i = 0; i < LIBRARY_BOOK_COUNT; i++)
    {
        if (Library_IsBookRead(i))
        {
            sNotebook->items[sNotebook->itemCount].name = Library_GetBookListName(i);
            sNotebook->items[sNotebook->itemCount].id = i;
            sNotebook->itemCount++;
        }
    }
    if (sNotebook->itemCount == 0)
    {
        sNotebook->items[0].name = sText_NoClues;
        sNotebook->items[0].id = NOTEBOOK_EMPTY_ID;
        sNotebook->itemCount = 1;
    }
}

static void BuildNaturesList(void)
{
    u32 i;

    sNotebook->itemCount = 0;
    for (i = 0; i < NUM_NATURES; i++)
    {
        if (Notebook_IsNatureCaught(i))
        {
            sNotebook->items[sNotebook->itemCount].name = gNaturesInfo[i].name;
            sNotebook->items[sNotebook->itemCount].id = i;
            sNotebook->itemCount++;
        }
    }
    SetEmptyEntryIfNone();
}

// keepPosition: coming back from reading a book, so the list stays where it was
static void ShowPageAt(u8 page, bool32 keepPosition)
{
    struct ListMenuTemplate template = sListTemplate;
    u32 shown;

    sNotebook->page = page;
    if (page == NOTEBOOK_MENU_CLUES)
        BuildCluesList();
    else if (page == NOTEBOOK_MENU_ABILITIES)
        BuildAbilitiesList();
    else if (page == NOTEBOOK_MENU_LIBRARY)
        BuildLibraryList();
    else
        BuildNaturesList();
    shown = min(sNotebook->itemCount, NOTEBOOK_LIST_ROWS);

    sNotebook->descWindowId = AddWindow(&sDescWindowTemplate);
    DrawStdWindowFrame(sNotebook->descWindowId, FALSE);
    sNotebook->listWindowId = AddWindow(&sListWindowTemplate);
    DrawStdWindowFrame(sNotebook->listWindowId, FALSE);

    template.items = sNotebook->items;
    template.moveCursorFunc = MoveCursor_Page;
    template.totalItems = sNotebook->itemCount;
    template.maxShowed = shown;
    template.windowId = sNotebook->listWindowId;
    if (!keepPosition)
    {
        sNotebook->scroll = 0;
        sNotebook->row = 0;
    }
    sNotebook->arrowScroll = sNotebook->scroll;
    sNotebook->listTaskId = ListMenuInit(&template, sNotebook->scroll, sNotebook->row);

    sNotebook->arrowTaskId = TASK_NONE;
    if (sNotebook->itemCount > NOTEBOOK_LIST_ROWS)
    {
        sNotebook->arrowTaskId = AddScrollIndicatorArrowPairParameterized(SCROLL_ARROW_UP,
            (sListWindowTemplate.tilemapLeft * 8) + (sListWindowTemplate.width * 4),
            sListWindowTemplate.tilemapTop * 8 - 4,
            (sListWindowTemplate.tilemapTop + sListWindowTemplate.height) * 8 + 4,
            sNotebook->itemCount - NOTEBOOK_LIST_ROWS,
            NOTEBOOK_ARROW_TAG, NOTEBOOK_ARROW_TAG, &sNotebook->arrowScroll);
    }
    CopyWindowToVram(sNotebook->listWindowId, COPYWIN_FULL);
}

static void ShowPage(u8 page)
{
    ShowPageAt(page, FALSE);
}

static void ClosePage(void)
{
    DestroyListMenuTask(sNotebook->listTaskId, &sNotebook->scroll, &sNotebook->row);
    if (sNotebook->arrowTaskId != TASK_NONE)
        RemoveScrollIndicatorArrowPair(sNotebook->arrowTaskId);
    ClearStdWindowAndFrameToTransparent(sNotebook->listWindowId, TRUE);
    RemoveWindow(sNotebook->listWindowId);
    ClearStdWindowAndFrameToTransparent(sNotebook->descWindowId, TRUE);
    RemoveWindow(sNotebook->descWindowId);
}

static void Task_NotebookPage(u8 taskId)
{
    s32 input = ListMenu_ProcessInput(sNotebook->listTaskId);

    ListMenuGetScrollAndRow(sNotebook->listTaskId, &sNotebook->arrowScroll, &sNotebook->row);
    if (sNotebook->page == NOTEBOOK_MENU_LIBRARY && input >= 0 && input < LIBRARY_BOOK_COUNT)
    {
        // A on a book: read it again in a normal text box, then come back to the list
        PlaySE(SE_SELECT);
        sNotebook->scroll = sNotebook->arrowScroll;
        ClosePage();
        ShowFieldMessage(Library_PrepareBookText(input));
        gTasks[taskId].func = Task_NotebookReadBook;
        return;
    }
    if (input != LIST_CANCEL)
        return; // A does nothing: the box at the bottom already describes the highlighted entry.

    PlaySE(SE_SELECT);
    ClosePage();
    ShowMainMenu(sNotebook->page);
    gTasks[taskId].func = Task_NotebookMenu;
}

static void Task_NotebookReadBook(u8 taskId)
{
    // the box reports "hidden" once the text has finished printing; it stays on screen until A or B
    if (!IsFieldMessageBoxHidden() || !JOY_NEW(A_BUTTON | B_BUTTON))
        return;
    HideFieldMessageBox();
    ShowPageAt(NOTEBOOK_MENU_LIBRARY, TRUE);
    gTasks[taskId].func = Task_NotebookPage;
}

static void PrintDescription(const u8 *text)
{
    FillWindowPixelBuffer(sNotebook->descWindowId, PIXEL_FILL(1));
    AddTextPrinterParameterized(sNotebook->descWindowId, FONT_NORMAL, text, 0, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(sNotebook->descWindowId, COPYWIN_FULL);
}

static void MoveCursor_Page(s32 id, bool8 onInit, struct ListMenu *list)
{
    if (!onInit)
        PlaySE(SE_SELECT);

    if (id == NOTEBOOK_EMPTY_ID)
    {
        if (sNotebook->page == NOTEBOOK_MENU_NATURES)
            PrintDescription(sText_NoNatures);
        else if (sNotebook->page == NOTEBOOK_MENU_ABILITIES)
            PrintDescription(sText_NoAbilities);
        else
            PrintDescription(sText_NoCluesDesc);
    }
    else if (sNotebook->page == NOTEBOOK_MENU_CLUES)
    {
        PrintDescription(sNotebookClues[id].text);
    }
    else if (sNotebook->page == NOTEBOOK_MENU_ABILITIES)
    {
        StringCopy(StringAppend(StringCopy(gStringVar4, gAbilitiesInfo[id].name), COMPOUND_STRING(":\n")),
                   gAbilitiesInfo[id].description);
        PrintDescription(gStringVar4);
    }
    else if (sNotebook->page == NOTEBOOK_MENU_LIBRARY)
    {
        StringAppend(StringCopy(gStringVar4, Library_GetBookTitle(id)), sText_ReadAgain);
        PrintDescription(gStringVar4);
    }
    else if (gNaturesInfo[id].statUp == gNaturesInfo[id].statDown)
    {
        PrintDescription(sText_NoStatChange);
    }
    else
    {
        u8 *str = StringCopy(gStringVar4, sText_Raises);
        str = StringAppend(str, sStatNames[gNaturesInfo[id].statUp]);
        str = StringAppend(str, sText_Lowers);
        str = StringAppend(str, sStatNames[gNaturesInfo[id].statDown]);
        StringAppend(str, sText_Period);
        PrintDescription(gStringVar4);
    }
}
