// MESSAGES on the PC (src/pc_messages.c), oldest first.

extern const u8 MomMail_01_Title[];
extern const u8 MomMail_01_Text[];
extern const u8 MomMail_01_EventScript_DadCalls[];

static const struct PCMessage sPCMessages[] =
{
    // Story dialogue 3867, then DAD's call 3868.
    {
        .title = MomMail_01_Title,
        .text = MomMail_01_Text,
        .unlockFlag = FLAG_DAD_MOM_TALK_DONE,
        .readFlag = FLAG_READ_MOM_MAIL_01,
        .afterScript = MomMail_01_EventScript_DadCalls,
        .afterFlag = FLAG_DAD_CALL_MOM_MAIL_01,
    },
};
