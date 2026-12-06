// BestRomHackEver Feature Plan Core #50: the NOTEBOOK key item.
// A small field menu (CLUES / NATURES / CLOSE). Each page is a scrolling list with a text box at the bottom
// that describes the highlighted entry.
//  - CLUES: one entry per clue in src/data/notebook_clues.h whose story flag is set.
//  - NATURES: the 25 natures; '???' until a POKéMON with that nature has been caught (recorded on every
//    catch, with or without the NOTEBOOK, in gSaveBlock3Ptr->naturesCaught).
#include "global.h"
#include "notebook.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "list_menu.h"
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
    NOTEBOOK_MENU_CLOSE,
};

#define NOTEBOOK_EMPTY_ID     1000
#define NOTEBOOK_LIST_ROWS    5 // 5 rows so the text box below fits 3 lines
#define NOTEBOOK_ARROW_TAG    0x1300

struct Notebook
{
    struct ListMenuItem items[NUM_NATURES];
    u16 scroll;
    u16 row;
    u16 arrowScroll;
    u8 menuWindowId;
    u8 listWindowId;
    u8 descWindowId;
    u8 listTaskId;
    u8 arrowTaskId;
    u8 page;
    u8 itemCount;
};

static EWRAM_DATA struct Notebook *sNotebook = NULL;

static void Task_NotebookMenu(u8 taskId);
static void Task_NotebookPage(u8 taskId);
static void ShowMainMenu(u8 selected);
static void ShowPage(u8 page);
static void ClosePage(void);
static void PrintDescription(const u8 *text);
static void MoveCursor_Page(s32 id, bool8 onInit, struct ListMenu *list);

static const u8 sText_Clues[] = _("CLUES");
static const u8 sText_Natures[] = _("NATURES");
static const u8 sText_Close[] = _("CLOSE");
static const u8 sText_Unknown[] = _("???");
static const u8 sText_NoClues[] = _("(empty)");
static const u8 sText_NoCluesDesc[] = _("Nothing written here yet.");
static const u8 sText_UnknownNature[] = _("Catch or photograph a POKéMON with\nthis nature to fill in this page.");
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
    {sText_Close,   NOTEBOOK_MENU_CLOSE},
};

static const struct WindowTemplate sMenuWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 9,
    .height = 6,
    .paletteNum = 15,
    .baseBlock = 0x8,
};

static const struct WindowTemplate sListWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 12,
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

    sNotebook->menuWindowId = AddWindow(&sMenuWindowTemplate);
    DrawStdWindowFrame(sNotebook->menuWindowId, FALSE);
    template.items = sMainMenuItems;
    template.totalItems = ARRAY_COUNT(sMainMenuItems);
    template.maxShowed = ARRAY_COUNT(sMainMenuItems);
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

static void BuildNaturesList(void)
{
    u32 i;

    for (i = 0; i < NUM_NATURES; i++)
    {
        sNotebook->items[i].name = Notebook_IsNatureCaught(i) ? gNaturesInfo[i].name : sText_Unknown;
        sNotebook->items[i].id = i;
    }
    sNotebook->itemCount = NUM_NATURES;
}

static void ShowPage(u8 page)
{
    struct ListMenuTemplate template = sListTemplate;
    u32 shown;

    sNotebook->page = page;
    if (page == NOTEBOOK_MENU_CLUES)
        BuildCluesList();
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
    sNotebook->scroll = 0;
    sNotebook->row = 0;
    sNotebook->arrowScroll = 0;
    sNotebook->listTaskId = ListMenuInit(&template, 0, 0);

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
    if (input != LIST_CANCEL)
        return; // A does nothing: the box at the bottom already describes the highlighted entry.

    PlaySE(SE_SELECT);
    ClosePage();
    ShowMainMenu(sNotebook->page);
    gTasks[taskId].func = Task_NotebookMenu;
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
        PrintDescription(sText_NoCluesDesc);
    }
    else if (sNotebook->page == NOTEBOOK_MENU_CLUES)
    {
        PrintDescription(sNotebookClues[id].text);
    }
    else if (!Notebook_IsNatureCaught(id))
    {
        PrintDescription(sText_UnknownNature);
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
