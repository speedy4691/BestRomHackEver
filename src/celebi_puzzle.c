// BestRomHackEver Scenes PETALBURG_WOODS_04 step 3: the smashed CELEBI statue, a 4x4 sliding-tile puzzle.
// 15 pieces and one gap (classic 15-puzzle). The D-pad slides the piece next to the gap into it (pressing LEFT
// moves the piece to the right of the gap left, and so on). B leaves and keeps the board in
// gSaveBlock3Ptr->celebiPuzzle (FLAG_CELEBI_PUZZLE_STARTED says there is one). A new board is shuffled with random
// legal slides from the solved board, so it can always be solved. When pieces 0-14 are in order, the last piece
// drops into the gap.
//
// Script use (data/maps/PetalburgWoods/scripts.inc):
//   setvar VAR_0x8004, 0 (continue the saved board) or 1 (new shuffle)
//   special CelebiPuzzle_Start
//   waitstate
//   VAR_RESULT = TRUE if solved.
#include "global.h"
#include "celebi_puzzle.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define GRID            4
#define NUM_CELLS       (GRID * GRID)
#define GAP             (NUM_CELLS - 1)   // piece 15 is the missing one; it drops in at the end
#define PIECE_TILES     4                 // 32x32 px per piece
#define BOARD_LEFT      2                 // tilemap position of the board (16x16 tiles)
#define BOARD_TOP       2
#define TILE_GAP        256
#define TILE_BACKDROP   257
#define SHUFFLE_MOVES   400

enum { WIN_HELP };

static const u32 sPieceTiles[] = INCGFX_U32("graphics/celebi_puzzle/pieces.png", ".4bpp");
static const u16 sPiecePalette[] = INCGFX_U16("graphics/celebi_puzzle/pieces.png", ".gbapal");

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0 },
    { .bg = 1, .charBaseIndex = 0, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_HELP] = { .bg = 0, .tilemapLeft = 19, .tilemapTop = 2, .width = 10, .height = 16, .paletteNum = 15, .baseBlock = 1 },
    DUMMY_WIN_TEMPLATE,
};

static const u8 sTextColors[] = { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY };

struct CelebiPuzzle
{
    u8 board[NUM_CELLS]; // board[cell] = piece shown there (GAP = empty)
    u8 tilemap[BG_SCREEN_SIZE] ALIGNED(4);
    u16 timer;
};

static EWRAM_DATA struct CelebiPuzzle *sPuzzle = NULL;

static void CB2_InitCelebiPuzzle(void);
static void Task_FadeIn(u8 taskId);
static void Task_Input(u8 taskId);
static void Task_LastPieceDrops(u8 taskId);
static void Task_FadeOut(u8 taskId);

// ---- board ------------------------------------------------------------------------------------------------

static u32 FindGap(void)
{
    u32 i;
    for (i = 0; i < NUM_CELLS; i++)
        if (sPuzzle->board[i] == GAP)
            return i;
    return GAP;
}

static bool32 IsSolved(void)
{
    u32 i;
    for (i = 0; i < NUM_CELLS; i++)
        if (sPuzzle->board[i] != i)
            return FALSE;
    return TRUE;
}

// Moves the piece at (gap + offset) into the gap. dx/dy: where that piece is, relative to the gap.
static bool32 TrySlide(s32 dx, s32 dy)
{
    u32 gap = FindGap();
    s32 x = (gap % GRID) + dx, y = (gap / GRID) + dy;
    u32 from;

    if (x < 0 || x >= GRID || y < 0 || y >= GRID)
        return FALSE;
    from = y * GRID + x;
    sPuzzle->board[gap] = sPuzzle->board[from];
    sPuzzle->board[from] = GAP;
    return TRUE;
}

static void ShuffleBoard(void)
{
    static const s8 sDirs[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
    u32 i, last = 4;

    for (i = 0; i < NUM_CELLS; i++)
        sPuzzle->board[i] = i;
    // Random legal slides from the solved board: always solvable (half of all random layouts are not).
    for (i = 0; i < SHUFFLE_MOVES || IsSolved(); i++)
    {
        u32 dir = Random() % 4;
        if ((dir ^ 1) == last) // don't just undo the previous slide
            continue;
        if (TrySlide(sDirs[dir][0], sDirs[dir][1]))
            last = dir;
    }
}

static void SaveBoard(void)
{
    u32 i;
    for (i = 0; i < NUM_CELLS / 2; i++)
        gSaveBlock3Ptr->celebiPuzzle[i] = sPuzzle->board[i * 2] | (sPuzzle->board[i * 2 + 1] << 4);
    FlagSet(FLAG_CELEBI_PUZZLE_STARTED);
}

// FALSE if the saved board isn't a valid arrangement (then a new one is shuffled).
static bool32 LoadBoard(void)
{
    u32 i, seen = 0;
    for (i = 0; i < NUM_CELLS; i++)
    {
        u8 b = gSaveBlock3Ptr->celebiPuzzle[i / 2];
        sPuzzle->board[i] = (i % 2) ? (b >> 4) : (b & 0xF);
        seen |= 1 << sPuzzle->board[i];
    }
    return seen == (1 << NUM_CELLS) - 1 && !IsSolved();
}

// ---- drawing ----------------------------------------------------------------------------------------------

static void DrawCell(u32 cell, u32 piece)
{
    u16 *map = (u16 *)sPuzzle->tilemap;
    u32 tx, ty;
    for (ty = 0; ty < PIECE_TILES; ty++)
    {
        for (tx = 0; tx < PIECE_TILES; tx++)
        {
            u32 tile;
            if (piece == NUM_CELLS) // the empty slot
                tile = TILE_GAP;
            else
                tile = ((piece / GRID) * PIECE_TILES + ty) * 16 + (piece % GRID) * PIECE_TILES + tx;
            map[(BOARD_TOP + (cell / GRID) * PIECE_TILES + ty) * 32 + BOARD_LEFT + (cell % GRID) * PIECE_TILES + tx] = tile;
        }
    }
}

static void DrawBoard(void)
{
    u32 i;
    for (i = 0; i < NUM_CELLS; i++)
        DrawCell(i, sPuzzle->board[i] == GAP ? NUM_CELLS : sPuzzle->board[i]);
    CopyBgTilemapBufferToVram(1);
}

static void PrintHelp(void)
{
    FillWindowPixelBuffer(WIN_HELP, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_HELP, FONT_NORMAL, 0, 1, sTextColors, TEXT_SKIP_DRAW, COMPOUND_STRING("CELEBI\nSTATUE"));
    AddTextPrinterParameterized3(WIN_HELP, FONT_SMALL, 0, 44, sTextColors, TEXT_SKIP_DRAW,
                                 COMPOUND_STRING("{DPAD_NONE}: slide a\npiece into the\nempty space.\n\n{B_BUTTON}: stop.\nYour progress\nis kept."));
    PutWindowTilemap(WIN_HELP);
    CopyWindowToVram(WIN_HELP, COPYWIN_FULL);
}

// ---- screen -----------------------------------------------------------------------------------------------

void CelebiPuzzle_Start(void)
{
    sPuzzle = AllocZeroed(sizeof(*sPuzzle));
    if (gSpecialVar_0x8004 != 0 || !FlagGet(FLAG_CELEBI_PUZZLE_STARTED) || !LoadBoard())
        ShuffleBoard();
    SaveBoard();
    gSpecialVar_Result = FALSE;
    SetMainCallback2(CB2_InitCelebiPuzzle);
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void CB2_InitCelebiPuzzle(void)
{
    u32 i;
    u16 *map;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    SetBgTilemapBuffer(1, sPuzzle->tilemap);
    for (i = 0; i < 4; i++)
    {
        SetGpuReg(REG_OFFSET_BG0HOFS + i * 4, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS + i * 4, 0);
    }
    LoadBgTiles(1, sPieceTiles, sizeof(sPieceTiles), 0);
    LoadPalette(sPiecePalette, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    map = (u16 *)sPuzzle->tilemap;
    for (i = 0; i < BG_SCREEN_SIZE / 2; i++)
        map[i] = TILE_BACKDROP;

    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    PrintHelp();
    DrawBoard();

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    ShowBg(0);
    ShowBg(1);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB);
    SetMainCallback2(MainCB2);
    CreateTask(Task_FadeIn, 0);
}

static void Task_FadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_Input;
}

static void Task_Input(u8 taskId)
{
    bool32 moved = FALSE;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        SaveBoard();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FadeOut;
        return;
    }
    // The piece on the opposite side of the gap moves (LEFT slides the piece right of the gap to the left).
    if (JOY_NEW(DPAD_LEFT))
        moved = TrySlide(1, 0);
    else if (JOY_NEW(DPAD_RIGHT))
        moved = TrySlide(-1, 0);
    else if (JOY_NEW(DPAD_UP))
        moved = TrySlide(0, 1);
    else if (JOY_NEW(DPAD_DOWN))
        moved = TrySlide(0, -1);
    else
        return;

    if (!moved)
        return;
    PlaySE(SE_BALL_TRAY_BALL);
    DrawBoard();
    SaveBoard();
    if (IsSolved())
    {
        sPuzzle->timer = 0;
        gTasks[taskId].func = Task_LastPieceDrops;
    }
}

// The last piece drops into the gap row by row, then a short pause.
static void Task_LastPieceDrops(u8 taskId)
{
    u16 *map = (u16 *)sPuzzle->tilemap;
    u32 t = ++sPuzzle->timer;

    if (t == 20 || t == 24 || t == 28 || t == 32)
    {
        // Rows of piece 15 appear from the bottom of its picture, sliding down into place.
        u32 shown = (t - 20) / 4 + 1, ty, tx;
        for (ty = 0; ty < PIECE_TILES; ty++)
        {
            for (tx = 0; tx < PIECE_TILES; tx++)
            {
                u32 tile = TILE_GAP;
                if (ty < shown)
                {
                    u32 srcRow = PIECE_TILES - shown + ty;
                    tile = ((GAP / GRID) * PIECE_TILES + srcRow) * 16 + (GAP % GRID) * PIECE_TILES + tx;
                }
                map[(BOARD_TOP + (GAP / GRID) * PIECE_TILES + ty) * 32 + BOARD_LEFT + (GAP % GRID) * PIECE_TILES + tx] = tile;
            }
        }
        CopyBgTilemapBufferToVram(1);
        if (t == 32)
            PlaySE(SE_M_STRENGTH);
    }
    else if (t == 90)
    {
        FlagClear(FLAG_CELEBI_PUZZLE_STARTED);
        gSpecialVar_Result = TRUE;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FadeOut;
    }
}

static void Task_FadeOut(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sPuzzle);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}
