// Red-eyed Pokémon (prototype): a red aura on the battle sprite.
//
// The flag is a spare bit on the Pokémon (MON_DATA_IS_RED_EYED), so whatever
// creates the wild mon (debug script now, per-area encounter data later) only
// has to set that bit on gEnemyParty.
//
// Static tint: same trick as the Dynamax/Tera tints. After the battler's palette
// is (re)loaded, red is blended in and copied into the *unfaded* buffer, which is
// the "base" palette that move/status anims and fades restore to. So the tint
// survives anything that restores the palette, and is re-applied by every code
// path that reloads it (send-out, switch-in, Bag/party return, Transform,
// substitute removal).
//
// Pulse + entry flash: one task blends a little extra red on top (faded buffer
// only), and pauses whenever something else may be using the palette.
#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "event_data.h"
#include "palette.h"
#include "pokemon.h"
#include "script.h"
#include "task.h"
#include "util.h"
#include "red_eyed.h"
#include "constants/opponents.h"
#include "constants/rgb.h"

#define RED_EYED_COLOR          RGB(31, 2, 2)
#define RED_EYED_BASE_COEFF     4   // static tint baked into the palette (0-16)
#define RED_EYED_PULSE_COEFF    4   // extra tint at the top of a pulse
#define RED_EYED_PULSE_FRAMES   96  // one full pulse, about 1.6 s
#define RED_EYED_FLASH_COEFF    12  // entry flash strength
#define RED_EYED_FLASH_FRAMES   30

#define tTimer      data[0]
#define tFlash(b)   data[1 + (b)]   // frames of entry flash left, per battler

static void Task_RedEyedPulse(u8 taskId);

bool32 IsBattlerRedEyed(enum BattlerId battler)
{
    if (battler >= gBattlersCount)
        return FALSE;
    return GetMonData(GetBattlerMon(battler), MON_DATA_IS_RED_EYED);
}

static u8 GetOrCreatePulseTask(void)
{
    u8 taskId = FindTaskIdByFunc(Task_RedEyedPulse);
    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_RedEyedPulse, 10);
    return taskId;
}

void RedEyed_ApplyTint(enum BattlerId battler, bool32 tintBgCopy)
{
    u32 offset;

    if (!IsBattlerRedEyed(battler))
        return;

    offset = OBJ_PLTT_ID(battler);
    BlendPalette(offset, 16, RED_EYED_BASE_COEFF, RED_EYED_COLOR);
    CpuCopy32(gPlttBufferFaded + offset, gPlttBufferUnfaded + offset, PLTT_SIZEOF(16));

    // Some move anims draw the mon on a BG layer using this copy of its palette.
    if (tintBgCopy)
    {
        offset = BG_PLTT_ID(8) + BG_PLTT_ID(battler);
        BlendPalette(offset, 16, RED_EYED_BASE_COEFF, RED_EYED_COLOR);
        CpuCopy32(gPlttBufferFaded + offset, gPlttBufferUnfaded + offset, PLTT_SIZEOF(16));
    }

    GetOrCreatePulseTask();
}

void RedEyed_StartEntryFlash(enum BattlerId battler)
{
    if (!IsBattlerRedEyed(battler))
        return;
    gTasks[GetOrCreatePulseTask()].tFlash(battler) = RED_EYED_FLASH_FRAMES;
}

// callnative: marks the wild mon made by setwildbattle as red-eyed.
void RedEyed_SetWildLeadRedEyed(struct ScriptContext *ctx)
{
    RedEyed_SetMonRedEyed(&gParties[B_TRAINER_OPPONENT_A][0]);
}

void RedEyed_SetMonRedEyed(struct Pokemon *mon)
{
    bool8 isRedEyed = TRUE;
    SetMonData(mon, MON_DATA_IS_RED_EYED, &isRedEyed);
}

// Overworld version of the tint: blend each colour toward red (index 0 is transparent).
// The overworld pulse (event_object_movement.c) calls this with a changing coeff (0-16).
void RedEyed_TintColorsCoeff(const u16 *src, u16 *dst, u32 count, u32 coeff)
{
    u32 i;
    s32 targetR = GET_R(RED_EYED_COLOR), targetG = GET_G(RED_EYED_COLOR), targetB = GET_B(RED_EYED_COLOR);

    dst[0] = src[0];
    for (i = 1; i < count; i++)
    {
        s32 r = GET_R(src[i]), g = GET_G(src[i]), b = GET_B(src[i]);
        r += ((targetR - r) * (s32)coeff) >> 4;
        g += ((targetG - g) * (s32)coeff) >> 4;
        b += ((targetB - b) * (s32)coeff) >> 4;
        dst[i] = RGB(r, g, b);
    }
}

void RedEyed_TintColors(const u16 *src, u16 *dst, u32 count)
{
    RedEyed_TintColorsCoeff(src, dst, count, RED_EYED_OBJ_BASE_COEFF);
}

static bool32 IsPaletteFree(enum BattlerId battler)
{
    struct BattleHealthboxInfo *healthbox = &gBattleSpritesDataPtr->healthBoxesData[battler];

    if (!IsBattlerSpritePresent(battler) || gSprites[gBattlerSpriteIds[battler]].invisible)
        return FALSE;
    if (gBattleSpritesDataPtr->battlerData[battler].behindSubstitute) // substitute doll uses this palette slot
        return FALSE;
    if (healthbox->ballAnimActive || healthbox->statusAnimActive || healthbox->specialAnimActive)
        return FALSE;
    return TRUE;
}

static void Task_RedEyedPulse(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 battler, half, wave, coeff, flash;

    if (!gMain.inBattle || gBattleOutcome != 0)
    {
        DestroyTask(taskId);
        return;
    }

    if (++tTimer >= RED_EYED_PULSE_FRAMES)
        tTimer = 0;

    // Only touch palettes on the battle screen itself (not the Bag/party menu),
    // and never while a move anim or a screen fade owns them.
    if (gMain.callback2 != BattleMainCB2 || gPaletteFade.active || gAnimScriptActive)
        return;

    half = RED_EYED_PULSE_FRAMES / 2;
    wave = (tTimer < half) ? tTimer : RED_EYED_PULSE_FRAMES - tTimer;  // 0 -> half -> 0
    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (!IsBattlerRedEyed(battler) || !IsPaletteFree(battler))
            continue;

        coeff = wave * RED_EYED_PULSE_COEFF / half;
        if (tFlash(battler) > 0)
        {
            flash = tFlash(battler) * RED_EYED_FLASH_COEFF / RED_EYED_FLASH_FRAMES;
            if (flash > coeff)
                coeff = flash;
            tFlash(battler)--;
        }
        // Blends from the unfaded (already tinted) palette, so coeff 0 = static tint.
        BlendPalette(OBJ_PLTT_ID(battler), 16, coeff, RED_EYED_COLOR);
    }
}

// Scenes OPENING_10 / PETALBURG_03 (playtest 2026-12-03): give the wild lead (made by setwildbattle) a set move.
// VAR_0x8004 = move. VAR_0x8005 = TRUE: it knows ONLY that move; FALSE: it learns it on top of its default
// level-up moves (forgetting the oldest one if all 4 slots are full).
void RedEyed_SetWildLeadMove(struct ScriptContext *ctx)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    enum Move move = gSpecialVar_0x8004;
    u32 i;

    if (gSpecialVar_0x8005)
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
            SetMonMoveSlot(mon, MOVE_NONE, i);
        SetMonMoveSlot(mon, move, 0);
    }
    else if (GiveMoveToMon(mon, move) == MON_HAS_MAX_MOVES)
    {
        DeleteFirstMoveAndGiveMoveToMon(mon, move);
    }
}

// PETALBURG_WOODS_04: give the wild lead (made by setwildbattle) exactly these moves, in this order.
// VAR_0x8004..VAR_0x8007 = moves (MOVE_NONE leaves a slot empty).
void RedEyed_SetWildLeadMoves(struct ScriptContext *ctx)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];

    SetMonMoveSlot(mon, gSpecialVar_0x8004, 0);
    SetMonMoveSlot(mon, gSpecialVar_0x8005, 1);
    SetMonMoveSlot(mon, gSpecialVar_0x8006, 2);
    SetMonMoveSlot(mon, gSpecialVar_0x8007, 3);
}

// Trainers whose whole team is red-eyed (red aura and +1 Atk / +1 Sp. Atk every turn, like wild ones).
// Their POKeMON also come out from beside the trainer instead of from a POKe BALL (RedEyed_IsSendOutWithoutBall).
static const u16 sRedEyedTrainers[] =
{
    TRAINER_GRUNT_PETALBURG_WOODS, // PETALBURG_WOODS_05: the TEAM MAGMA GRUNT (red-eyed POOCHYENA and ZUBAT)
};

static bool32 IsRedEyedTrainer(u32 trainerId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRedEyedTrainers); i++)
    {
        if (sRedEyedTrainers[i] == trainerId)
            return TRUE;
    }
    return FALSE;
}

void RedEyed_TryMarkTrainerParty(struct Pokemon *party, u32 trainerId)
{
    u32 i;

    if (!IsRedEyedTrainer(trainerId))
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE)
            RedEyed_SetMonRedEyed(&party[i]);
    }
}

// TRUE for an opposing battler whose trainer is in sRedEyedTrainers: no POKe BALL send-out animation.
bool32 RedEyed_IsSendOutWithoutBall(enum BattlerId battler)
{
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || IsOnPlayerSide(battler))
        return FALSE;
    return IsRedEyedTrainer(GetBattlerPosition(battler) == B_POSITION_OPPONENT_RIGHT && (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS)
                            ? TRAINER_BATTLE_PARAM.opponentB : TRAINER_BATTLE_PARAM.opponentA);
}

// Core #54 (playtest 2026-12-03): a wild battle against a red-eyed POKéMON can't be escaped by either side.
// Blocked while this is TRUE: RUN, escape items, Run Away / SMOKE BALL (src/battle_main.c), the faint
// "Use next POKéMON?" question (data/battle_scripts_1.s), Teleport (both sides), Roar / Whirlwind ending the
// battle, Emergency Exit / Wimp Out, and the wild POKéMON fleeing. Whiteout still works as normal.
bool32 IsRedEyedWildBattle(void)
{
    u32 i;

    if (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_SAFARI))
        return FALSE;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES) != SPECIES_NONE
         && GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_IS_RED_EYED))
            return TRUE;
    }
    return FALSE;
}

