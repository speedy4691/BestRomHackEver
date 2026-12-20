RustboroCity_Flat3_MapScripts::
	.byte 0

@ Story dialogue 3853.
RustboroCity_Flat3_EventScript_Dropout::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_RUSTBORO_HYPER_POTION, RustboroCity_Flat3_EventScript_DropoutAfter
	msgbox RustboroCity_Flat3_Text_Dropout, MSGBOX_DEFAULT
	giveitem ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_RUSTBORO_HYPER_POTION
	release
	end

RustboroCity_Flat3_EventScript_DropoutAfter::
	msgbox RustboroCity_Flat3_Text_DropoutAfter, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_Text_Dropout:
	.string "I really thought I'd make it through the\n"
	.string "trainer school.\p"
	.string "Here, I don't need this anymore.$"

RustboroCity_Flat3_Text_DropoutAfter:
	.string "Maybe you'll do better than I did.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_Flat3_EventScript_HouseNPC_06::
	msgbox RustboroCity_Flat3_Text_HouseNPC_06, MSGBOX_NPC
	end

RustboroCity_Flat3_Text_HouseNPC_06:
	.string "My cousin flunked out of the trainer\n"
	.string "school and joined TEAM AQUA.\p"
	.string "He says some kids got bailed out of\n"
	.string "their second fail. Sounds like sour\l"
	.string "grapes to me.$"

RustboroCity_Flat3_EventScript_HouseNPC_04::
	msgbox RustboroCity_Flat3_Text_HouseNPC_04, MSGBOX_NPC
	end

RustboroCity_Flat3_Text_HouseNPC_04:
	.string "I keep my whole team in BILL's PC.\p"
	.string "Sure, they lose a little EXP, but RARE\n"
	.string "CANDIES are so cheap now!$"
