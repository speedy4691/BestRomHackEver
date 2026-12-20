RustboroCity_House5_MapScripts::
	.byte 0

@ Story dialogue 3848.
RustboroCity_House5_EventScript_RetiredChemist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_RUSTBORO_RARE_CANDY, RustboroCity_House5_EventScript_RetiredChemistAfter
	msgbox RustboroCity_House5_Text_RetiredChemist, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_RUSTBORO_RARE_CANDY
	msgbox RustboroCity_House5_Text_RetiredChemistGiven, MSGBOX_DEFAULT
	release
	end

RustboroCity_House5_EventScript_RetiredChemistAfter::
	msgbox RustboroCity_House5_Text_RetiredChemistAfter, MSGBOX_DEFAULT
	release
	end

RustboroCity_House5_Text_RetiredChemist:
	.string "I spent thirty years at DEVON CORP\n"
	.string "making these.\p"
	.string "Here, take one.$"

RustboroCity_House5_Text_RetiredChemistGiven:
	.string "…Not sure I'm proud of it.$"

RustboroCity_House5_Text_RetiredChemistAfter:
	.string "Use it wisely.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_House5_EventScript_HouseNPC_02::
	msgbox RustboroCity_House5_Text_HouseNPC_02, MSGBOX_NPC
	end

RustboroCity_House5_Text_HouseNPC_02:
	.string "The hyper train is free, you know. I ride\n"
	.string "it just to look out the window.$"

RustboroCity_House5_EventScript_HouseNPC_11::
	msgbox RustboroCity_House5_Text_HouseNPC_11, MSGBOX_NPC
	end

RustboroCity_House5_Text_HouseNPC_11:
	.string "Every TRAINER needs a license to grow\n"
	.string "their POKéMON past the cap.\p"
	.string "Back in my day we just trained. Now\n"
	.string "there's paperwork for everything.$"
