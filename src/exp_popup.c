// BestRomHackEver Feature Plan Core #68: the EXP pop-up box.
// After each defeated or caught POKéMON, Cmd_getexp (src/battle_script_commands.c) works out every party slot's EXP
// and EVs first, then shows ONE box styled like the level-up stat box instead of the old EXP messages:
//   {NAME}  +N EXP  [+1 SPEED ...]      one line per party POKéMON that got EXP (party order)
//   EXP BANK  +N                        only when EXP went to the EXP BANK
// The EV part only shows with FLAG_UNLOCKED_EV_POPUP. One A or B press closes it; then the EXP bars and level-ups
// play as before. No box if nobody got EXP and nothing was banked.
//
// Layout: room for 6 POKéMON + the bank line = 7 lines of 16 px = 14 tiles tall. The box is always that size, even
// with fewer lines (they're filled from the top, the rest stays blank). It fits between the top
// of the screen and the bottom edge (frame rows 4-19). Without EVs it is 15 tiles wide on the right (like the
// level-up box); with EVs it spans the whole screen (28 tiles inside).
// The box is drawn on BG1 like the level-up box. Its window is added only while it is open.
// After the battle intro, BG1 and BG2 share BG0's charblock (battle_intro.c sets their char base to 0), so BG1 tile N
// IS BG0 tile N. The box's tiles start at 0x100, like the level-up box, and use at most 392 tiles (0x100-0x287): the
// YES/NO box, level-up box and banner, action menu/prompt and spare tiles. All of those redraw themselves whenever
// they are shown again. Tiles below 0x100 must never be used: 0x090-0x0F7 is the bottom message window (B_WIN_MSG),
// and drawing there turned the bottom bar red and garbled (playtest V25).
#include "global.h"
#include "exp_popup.h"
#include "battle.h"
#include "battle_script_commands.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "menu.h"
#include "pokemon.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"

#define POPUP_LINE_HEIGHT    16
#define POPUP_MAX_LINES      (PARTY_SIZE + 1)
#define POPUP_WIDTH_EXP      15 // tiles inside the frame, no EV column
#define POPUP_WIDTH_EVS      28 // tiles inside the frame, with the EV column
#define POPUP_EXP_RIGHT_EXP  118 // right edge (px) of the "+N EXP" column, no EV column
#define POPUP_EXP_RIGHT_EVS  110 // ...with the EV column
#define POPUP_EV_X           116 // where the EV column starts
#define POPUP_BASE_BLOCK     0x100
#define POPUP_LAST_TILE      0x290 // B_WIN_PP and the move menu windows start here
STATIC_ASSERT(POPUP_BASE_BLOCK + POPUP_WIDTH_EVS * POPUP_MAX_LINES * 2 <= POPUP_LAST_TILE, ExpPopupTilesFit);
#define POPUP_FRAME_RIGHT    29
#define POPUP_FRAME_BOTTOM   19

enum
{
    POPUP_STATE_START,
    POPUP_STATE_WAIT_DRAW,
    POPUP_STATE_WAIT_INPUT,
    POPUP_STATE_WAIT_CLOSE,
};

struct ExpPopup
{
    u32 exp[PARTY_SIZE];
    u8 evGain[PARTY_SIZE][NUM_STATS]; // MON_DATA_HP_EV order
    u32 banked;
    u8 state;
    u8 windowId;
    u8 frameLeft;
    u8 frameTop;
};

static EWRAM_DATA struct ExpPopup sExpPopup = {0};

static const u8 sText_Exp[] = _(" EXP");
static const u8 sText_ExpBank[] = _("EXP BANK");
static const u8 sText_Plus[] = _("+");

// Display order (HP, ATK, DEF, SP. ATK, SP. DEF, SPEED) as indexes into the MON_DATA_HP_EV order.
static const u8 sEvDisplayOrder[NUM_STATS] = {STAT_HP, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED};
static const u8 *const sEvNamesLong[NUM_STATS] =
{
    [STAT_HP]    = COMPOUND_STRING("HP"),
    [STAT_ATK]   = COMPOUND_STRING("ATTACK"),
    [STAT_DEF]   = COMPOUND_STRING("DEFENSE"),
    [STAT_SPEED] = COMPOUND_STRING("SPEED"),
    [STAT_SPATK] = COMPOUND_STRING("SP. ATK"),
    [STAT_SPDEF] = COMPOUND_STRING("SP. DEF"),
};
// Used instead when a line's EVs don't fit with the long names.
static const u8 *const sEvNamesShort[NUM_STATS] =
{
    [STAT_HP]    = COMPOUND_STRING("HP"),
    [STAT_ATK]   = COMPOUND_STRING("ATK"),
    [STAT_DEF]   = COMPOUND_STRING("DEF"),
    [STAT_SPEED] = COMPOUND_STRING("SPE"),
    [STAT_SPATK] = COMPOUND_STRING("SPA"),
    [STAT_SPDEF] = COMPOUND_STRING("SPD"),
};

void ExpPopup_Reset(void)
{
    memset(&sExpPopup, 0, sizeof(sExpPopup));
}

void ExpPopup_GetEVs(struct Pokemon *mon, u8 *evs)
{
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
        evs[i] = GetMonData(mon, MON_DATA_HP_EV + i);
}

void ExpPopup_SetLine(u32 partyId, u32 exp, const u8 *evsBefore)
{
    u8 evsAfter[NUM_STATS];
    u32 i;

    if (partyId >= PARTY_SIZE)
        return;
    sExpPopup.exp[partyId] = exp;
    ExpPopup_GetEVs(&gParties[B_TRAINER_PLAYER][partyId], evsAfter);
    for (i = 0; i < NUM_STATS; i++)
        sExpPopup.evGain[partyId][i] = (evsAfter[i] > evsBefore[i]) ? evsAfter[i] - evsBefore[i] : 0;
}

void ExpPopup_SetBanked(u32 exp)
{
    sExpPopup.banked = exp;
}

static bool32 HasEvGain(u32 partyId)
{
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        if (sExpPopup.evGain[partyId][i] != 0)
            return TRUE;
    }
    return FALSE;
}

static bool32 HasLine(u32 partyId, bool32 showEvs)
{
    return sExpPopup.exp[partyId] != 0 || (showEvs && HasEvGain(partyId));
}

static void BuildEvString(u8 *dest, u32 partyId, const u8 *const *names)
{
    u32 i;
    u8 num[4];

    dest[0] = EOS;
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 stat = sEvDisplayOrder[i];
        if (sExpPopup.evGain[partyId][stat] == 0)
            continue;
        if (dest[0] != EOS)
            StringAppend(dest, gText_Space);
        StringAppend(dest, sText_Plus);
        ConvertIntToDecimalStringN(num, sExpPopup.evGain[partyId][stat], STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(dest, num);
        StringAppend(dest, gText_Space);
        StringAppend(dest, names[stat]);
    }
}

static void PrintAt(const u8 *str, u32 x, u32 y)
{
    static const u8 color[3] = {TEXT_DYNAMIC_COLOR_5, TEXT_DYNAMIC_COLOR_4, TEXT_DYNAMIC_COLOR_6};

    AddTextPrinterParameterized3(sExpPopup.windowId, FONT_NARROW, x, y, color, TEXT_SKIP_DRAW, str);
}

static void PrintRightAligned(const u8 *str, u32 right, u32 y)
{
    s32 width = GetStringWidth(FONT_NARROW, str, 0);
    PrintAt(str, (width < (s32)right) ? right - width : 0, y);
}

static void DrawLines(bool32 showEvs)
{
    u32 i, y = 0;
    u32 expRight = showEvs ? POPUP_EXP_RIGHT_EVS : POPUP_EXP_RIGHT_EXP;
    u8 text[64];
    u8 num[12];

    FillWindowPixelBuffer(sExpPopup.windowId, PIXEL_FILL(TEXT_DYNAMIC_COLOR_5));
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!HasLine(i, showEvs))
            continue;
        GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_NICKNAME, text);
        StringGet_Nickname(text);
        PrintAt(text, 0, y);

        StringCopy(text, sText_Plus);
        ConvertIntToDecimalStringN(num, sExpPopup.exp[i], STR_CONV_MODE_LEFT_ALIGN, 7);
        StringAppend(text, num);
        StringAppend(text, sText_Exp);
        PrintRightAligned(text, expRight, y);

        if (showEvs && HasEvGain(i))
        {
            BuildEvString(text, i, sEvNamesLong);
            if (GetStringWidth(FONT_NARROW, text, 0) > POPUP_WIDTH_EVS * 8 - POPUP_EV_X)
                BuildEvString(text, i, sEvNamesShort);
            PrintAt(text, POPUP_EV_X, y);
        }
        y += POPUP_LINE_HEIGHT;
    }
    if (sExpPopup.banked != 0)
    {
        PrintAt(sText_ExpBank, 0, y);
        StringCopy(text, sText_Plus);
        ConvertIntToDecimalStringN(num, sExpPopup.banked, STR_CONV_MODE_LEFT_ALIGN, 10);
        StringAppend(text, num);
        PrintRightAligned(text, expRight, y);
    }
}

// Returns FALSE if there is nothing to show (or the window can't be made); otherwise draws the box.
static bool32 OpenPopup(void)
{
    struct WindowTemplate template;
    bool32 showEvs = FlagGet(FLAG_UNLOCKED_EV_POPUP);
    u32 i, lines = 0, width;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (HasLine(i, showEvs))
            lines++;
    }
    if (sExpPopup.banked != 0)
        lines++;
    if (lines == 0)
        return FALSE;

    width = showEvs ? POPUP_WIDTH_EVS : POPUP_WIDTH_EXP;
    template.bg = 1;
    template.tilemapLeft = POPUP_FRAME_RIGHT - width;
    // Always the full 6 POKeMON + EXP BANK size (playtest V26), whatever the party size; unused lines stay blank.
    template.tilemapTop = POPUP_FRAME_BOTTOM - POPUP_MAX_LINES * 2;
    template.width = width;
    template.height = POPUP_MAX_LINES * 2;
    template.paletteNum = 5;
    template.baseBlock = POPUP_BASE_BLOCK;
    sExpPopup.windowId = AddWindow(&template);
    if (sExpPopup.windowId == WINDOW_NONE)
        return FALSE;
    sExpPopup.frameLeft = template.tilemapLeft - 1;
    sExpPopup.frameTop = template.tilemapTop - 1;

    // Same BG setup as the level-up box (Cmd_drawlvlupbox): draw out of view, then scroll it in once copied.
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 256;
    SetBgAttribute(0, BG_ATTR_PRIORITY, 1);
    SetBgAttribute(1, BG_ATTR_PRIORITY, 0);
    ShowBg(0);
    ShowBg(1);
    HandleBattleWindow(sExpPopup.frameLeft, sExpPopup.frameTop, POPUP_FRAME_RIGHT, POPUP_FRAME_BOTTOM, WINDOW_BG1);
    DrawLines(showEvs);
    PutWindowTilemap(sExpPopup.windowId);
    CopyWindowToVram(sExpPopup.windowId, COPYWIN_FULL);
    return TRUE;
}

bool32 ExpPopup_Update(void)
{
    switch (sExpPopup.state)
    {
    case POPUP_STATE_START:
        if (TESTING || !OpenPopup())
            return FALSE;
        sExpPopup.state = POPUP_STATE_WAIT_DRAW;
        break;
    case POPUP_STATE_WAIT_DRAW:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            gBattle_BG1_Y = 0;
            sExpPopup.state = POPUP_STATE_WAIT_INPUT;
        }
        break;
    case POPUP_STATE_WAIT_INPUT:
        if (JOY_NEW(A_BUTTON | B_BUTTON) || RECORDED_WILD_BATTLE)
        {
            PlaySE(SE_SELECT);
            HandleBattleWindow(sExpPopup.frameLeft, sExpPopup.frameTop, POPUP_FRAME_RIGHT, POPUP_FRAME_BOTTOM, WINDOW_BG1 | WINDOW_CLEAR);
            CopyBgTilemapBufferToVram(1);
            RemoveWindow(sExpPopup.windowId);
            sExpPopup.windowId = WINDOW_NONE;
            sExpPopup.state = POPUP_STATE_WAIT_CLOSE;
        }
        break;
    case POPUP_STATE_WAIT_CLOSE:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            SetBgAttribute(0, BG_ATTR_PRIORITY, 0);
            SetBgAttribute(1, BG_ATTR_PRIORITY, 1);
            ShowBg(0);
            ShowBg(1);
            sExpPopup.state = POPUP_STATE_START;
            return FALSE;
        }
        break;
    }
    return TRUE;
}
