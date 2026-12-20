#include "global.h"
#include "event_data.h"
#include "field_message_box.h"
#include "list_menu.h"
#include "malloc.h"
#include "pc_messages.h"
#include "script.h"
#include "script_menu.h"
#include "string_util.h"
#include "constants/flags.h"

// Scenes row 89: MESSAGES on the POKéMON CENTER PC. A message shows up once its unlock flag is set and can be read again
// any time. To add one: a line in src/data/pc_messages.h and its texts in data/scripts/pc_messages.inc.

struct PCMessage
{
    const u8 *title;       // in the list
    const u8 *text;
    const u8 *afterScript; // runs once, the first time the player closes the PC after reading it (NULL = nothing)
    u16 unlockFlag;
    u16 readFlag;
    u16 afterFlag;
};

#include "data/pc_messages.h"

bool32 PCMessages_HasAny(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPCMessages); i++)
    {
        if (FlagGet(sPCMessages[i].unlockFlag))
            return TRUE;
    }
    return FALSE;
}

bool32 PCMessages_HasUnread(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPCMessages); i++)
    {
        if (FlagGet(sPCMessages[i].unlockFlag) && !FlagGet(sPCMessages[i].readFlag))
            return TRUE;
    }
    return FALSE;
}

// callnative, before dynmultistack: lists the messages, newest first.
void PCMessages_BuildList(struct ScriptContext *ctx)
{
    s32 i;

    for (i = ARRAY_COUNT(sPCMessages) - 1; i >= 0; i--)
    {
        struct ListMenuItem item;
        u8 *name;

        if (!FlagGet(sPCMessages[i].unlockFlag))
            continue;
        name = Alloc(100);
        StringExpandPlaceholders(name, sPCMessages[i].title);
        if (!FlagGet(sPCMessages[i].readFlag))
            StringAppend(name, COMPOUND_STRING(" (NEW)"));
        item.name = name;
        item.id = i;
        MultichoiceDynamic_PushElement(item);
    }
}

// callnative: shows the message picked in the list (VAR_RESULT) and marks it as read.
void PCMessages_Show(struct ScriptContext *ctx)
{
    const struct PCMessage *message = &sPCMessages[gSpecialVar_Result];

    FlagSet(message->readFlag);
    ShowFieldMessage(message->text);
}

// callnative, when the PC is switched off.
void PCMessages_RunAfterScript(struct ScriptContext *ctx)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPCMessages); i++)
    {
        if (sPCMessages[i].afterScript == NULL || !FlagGet(sPCMessages[i].readFlag) || FlagGet(sPCMessages[i].afterFlag))
            continue;
        FlagSet(sPCMessages[i].afterFlag);
        ScriptCall(ctx, sPCMessages[i].afterScript);
        return;
    }
}
