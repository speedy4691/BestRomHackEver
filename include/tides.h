#ifndef GUARD_TIDES_H
#define GUARD_TIDES_H

// Core #27 / Scenes row 87: tides (src/tides.c).

enum TideDebugMode
{
    TIDE_DEBUG_OFF, // real tide
    TIDE_DEBUG_HIGH,
    TIDE_DEBUG_LOW_SPRING,
    TIDE_DEBUG_LOW_NEAP,
};

void Tides_OnMapLoad(bool32 fromSave);
void Tides_Update(void);
bool32 Tides_IsPlayerOnFlats(void);
bool32 Tides_IsUnderWater(s32 x, s32 y);
void Tides_SetDebugMode(u32 mode);
u16 Tides_BufferDebugInfo(void);

#endif // GUARD_TIDES_H
