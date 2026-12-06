OldaleTown_House2_MapScripts::
	.byte 0

@ Story dialogue rows 3701-3702 (playtest 2026-11-30): this is the berry house. The woman gives the BERRY POUCH
@ (Core #46: without it BERRY trees can't be picked); the boy talks about BERRY POKé BALLS (feature comes later).
@ The LEMONADE is hidden in the potted plant at 10,7.
OldaleTown_House2_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_BERRY_POUCH, OldaleTown_House2_EventScript_FoundBerries
	msgbox OldaleTown_House2_Text_HaveASpare, MSGBOX_DEFAULT
	giveitem ITEM_BERRY_POUCH
	setflag FLAG_RECEIVED_BERRY_POUCH
	msgbox OldaleTown_House2_Text_PickBerriesNow, MSGBOX_DEFAULT
	release
	end

OldaleTown_House2_EventScript_FoundBerries::
	msgbox OldaleTown_House2_Text_FoundAnyBerries, MSGBOX_DEFAULT
	release
	end

OldaleTown_House2_EventScript_Man::
	msgbox OldaleTown_House2_Text_BerriesIntoBalls, MSGBOX_NPC
	end

OldaleTown_House2_Text_HaveASpare:
	.string "Oh, you don't have a BERRY POUCH?\p"
	.string "You can't carry BERRIES around\n"
	.string "without one!\p"
	.string "Here, I've got a spare.$"

OldaleTown_House2_Text_PickBerriesNow:
	.string "Now you can pick BERRIES from any\n"
	.string "BERRY tree you find.$"

OldaleTown_House2_Text_FoundAnyBerries:
	.string "Found any good BERRIES yet?$"

@ Story dialogue row 3702 (2026-12-03): CELEBI protects the BERRIES (replaces the berry-ball rumour).
OldaleTown_House2_Text_BerriesIntoBalls:
	.string "The BERRIES around here are the best\n"
	.string "in HOENN.\p"
	.string "My wife says it's because CELEBI,\n"
	.string "the guardian of PETALBURG WOODS,\l"
	.string "protects them.$"
