@ Scenes row 82 (4): the LUMBERJACK's house, DEVON CORP's payment for clearing ROUTE 116. Interior: the SLATEPORT
@ POKéMON FAN CLUB's layout. He gives HM CUT (the CUTTER in RUSTBORO no longer does). Story dialogue 3815.
Route116_LumberjacksHouse_MapScripts::
	.byte 0

Route116_LumberjacksHouse_EventScript_Lumberjack::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_CUT, Route116_LumberjacksHouse_EventScript_MissTrees
	msgbox Route116_LumberjacksHouse_Text_TakeThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_CUT
	setflag FLAG_RECEIVED_HM_CUT
	msgbox Route116_LumberjacksHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

Route116_LumberjacksHouse_EventScript_MissTrees::
	msgbox Route116_LumberjacksHouse_Text_MissTrees, MSGBOX_DEFAULT
	release
	end

Route116_LumberjacksHouse_Text_TakeThis:
	.string "LUMBERJACK: This used to be the most\n"
	.string "beautiful mountain pass in HOENN.\p"
	.string "Forest as far as you could see.\p"
	.string "Then DEVON CORP paid me to cut it all\n"
	.string "down for their new hyper train.\p"
	.string "They paid me well. Got this big house\n"
	.string "out of it.\p"
	.string "…Funny. I don't enjoy the view\n"
	.string "anymore.\p"
	.string "Here, take it.$"

Route116_LumberjacksHouse_Text_ExplainCut:
	.string "CUT chops down small trees that block\n"
	.string "your way.\p"
	.string "In this ROM hack you don't have to\n"
	.string "teach it to a POKéMON. As long as one of\l"
	.string "your POKéMON could learn it, you can use\l"
	.string "it.$"

Route116_LumberjacksHouse_Text_MissTrees:
	.string "I miss those trees.$"
