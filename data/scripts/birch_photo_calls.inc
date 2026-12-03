@ Story dialogue rows 3703-3705: PROF. BIRCH calls after the battle in which the 2nd, 3rd and 4th red-eyed
@ POKéMON is photographed (the WURMPLE on ROUTE 103 is the 1st; that call is in Route103/scripts.inc). Call this
@ after any red-eyed battle; it only rings when the count went up since his last call (VAR_BIRCH_RED_EYED_CALLS).
@ The 5th photo is the quest reward (QUEST_BIRCH_PHOTOS, not built yet).
EventScript_BirchRedEyedPhotoCall::
	specialvar VAR_RESULT, GetRedEyedPhotoCount
	goto_if_le VAR_RESULT, VAR_BIRCH_RED_EYED_CALLS, EventScript_BirchRedEyedPhotoCallNone
	copyvar VAR_BIRCH_RED_EYED_CALLS, VAR_RESULT
	goto_if_lt VAR_RESULT, 2, EventScript_BirchRedEyedPhotoCallNone
	goto_if_gt VAR_RESULT, 4, EventScript_BirchRedEyedPhotoCallNone
	delay 30
	call_if_eq VAR_RESULT, 2, EventScript_BirchRedEyedPhotoCall2
	call_if_eq VAR_RESULT, 3, EventScript_BirchRedEyedPhotoCall3
	call_if_eq VAR_RESULT, 4, EventScript_BirchRedEyedPhotoCall4
	waitmessage
	closemessage
EventScript_BirchRedEyedPhotoCallNone::
	return

EventScript_BirchRedEyedPhotoCall2::
	pokenavcall Text_BirchRedEyedPhotoCall2
	return

EventScript_BirchRedEyedPhotoCall3::
	pokenavcall Text_BirchRedEyedPhotoCall3
	return

EventScript_BirchRedEyedPhotoCall4::
	pokenavcall Text_BirchRedEyedPhotoCall4
	return

Text_BirchRedEyedPhotoCall2:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! I got your\n"
	.string "new picture!\p"
	.string "Did you notice it got stronger every\n"
	.string "turn? Its ATTACK and SP. ATK just\l"
	.string "kept going up.\p"
	.string "I've never seen POKéMON do that on\n"
	.string "their own.\p"
	.string "That's 2 so far. Keep it up!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

Text_BirchRedEyedPhotoCall3:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: Another one!\n"
	.string "That's 3!\p"
	.string "Same as before. The longer the\n"
	.string "battle went, the stronger it got.\p"
	.string "It's like they get angrier the\n"
	.string "longer you fight them.\p"
	.string "Be careful out there!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

Text_BirchRedEyedPhotoCall4:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: That's 4!\n"
	.string "Just one more!\p"
	.string "ATTACK and SP. ATK, rising every\n"
	.string "turn, every single time.\p"
	.string "Whatever's causing this, it isn't\n"
	.string "random.\p"
	.string "Get me one more and I'll have a\n"
	.string "surprise for you!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

@ BestRomHackEver Core #50 (Story dialogue rows 3709-3710): shown after a battle that adds a NOTEBOOK clue.
gText_AddedNoteToNotebook::
	.string "{PLAYER} added a note to the NOTEBOOK.$"
