@ Story dialogue row 3703 (lore 2026-12-11): PROF. BIRCH's photo quest is 3 fixed photos (the PETALBURG RATTATA,
@ the WOODS BRELOOM, a red-eyed POKéMON north of RUSTBORO), and each call is tied to its photo. The WURMPLE call that
@ starts the quest is in Route103/scripts.inc, the BRELOOM call in PetalburgWoods/scripts.inc. The generic photo-count
@ calls (rows 3704-3705) are retired. Called once, when the photographed RATTATA leaves after a won battle.
EventScript_BirchRattataPhotoCall::
	delay 30
	pokenavcall Text_BirchRattataPhotoCall
	waitmessage
	closemessage
	return

Text_BirchRattataPhotoCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! I got your\n"
	.string "picture of that RATTATA!\p"
	.string "Did you notice it got stronger every\n"
	.string "turn? Its ATTACK and SP. ATK just\l"
	.string "kept going up.\p"
	.string "I've never seen POKéMON do that on\n"
	.string "their own.\p"
	.string "That's 1 so far. 2 more to go!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

@ BestRomHackEver Core #50 (Story dialogue rows 3709-3710): shown after a battle that adds a NOTEBOOK clue.
gText_AddedNoteToNotebook::
	.string "{PLAYER} added a note to the NOTEBOOK.$"
