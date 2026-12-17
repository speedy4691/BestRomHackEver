@ Texts for the PC's MESSAGES (src/data/pc_messages.h).

@ Story dialogue 3867.
MomMail_01_Title::
	.string "MOM$"

MomMail_01_Text::
	.string "Hi sweetie!\p"
	.string "Sorry I missed you in RUSTBORO. The\n"
	.string "FORTREE team needed me for a few\l"
	.string "weeks.\p"
	.string "Work is busy, but I'm doing fine. I can't\n"
	.string "say much about the project.\p"
	.string "Everything we send goes through the\n"
	.string "DEVON CORP servers, you know.\p"
	.string "Tell your dad not to worry.\p"
	.string "And don't forget to water my plants!\p"
	.string "Love, mom$"

@ Story dialogue 3868, when the PC is closed. The "…" is the player's silent answer.
MomMail_01_EventScript_DadCalls::
	delay 30
	pokenavcall MatchCall_Text_DadMomMail_01
	waitmessage
	closemessage
	return

MatchCall_Text_DadMomMail_01:
	.string "DAD: {PLAYER}! Did you hear anything\n"
	.string "from mom?\p"
	.string "…\p"
	.string "She's fine? Good…\p"
	.string "Wait, water her plants?\p"
	.string "Hmm, I didn't see any plants when we\n"
	.string "moved…\p"
	.string "I'll check the boxes one more time.$"
