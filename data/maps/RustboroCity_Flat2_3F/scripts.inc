RustboroCity_Flat2_3F_MapScripts::
	.byte 0

RustboroCity_Flat2_3F_EventScript_DevonEmployee::
	msgbox RustboroCity_Flat2_3F_Text_PresidentCollectsRareStones, MSGBOX_NPC
	end

RustboroCity_Flat2_3F_EventScript_Woman::
	msgbox RustboroCity_Flat2_3F_Text_PresidentsSonAlsoCollectsRareStones, MSGBOX_NPC
	end

RustboroCity_Flat2_3F_Text_PresidentCollectsRareStones:
	.string "DEVON's PRESIDENT likes to collect\n"
	.string "rare stones.$"

RustboroCity_Flat2_3F_Text_PresidentsSonAlsoCollectsRareStones:
	.string "I think the PRESIDENT's son also\n"
	.string "collects rare stones.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_Flat2_3F_EventScript_HouseNPC_07::
	msgbox RustboroCity_Flat2_3F_Text_HouseNPC_07, MSGBOX_NPC
	end

RustboroCity_Flat2_3F_Text_HouseNPC_07:
	.string "Did you hear about the hyper train\n"
	.string "tracks on ROUTE 116?\p"
	.string "The news says TEAM MAGMA might be\n"
	.string "involved. I'm locking my door at night.$"

RustboroCity_Flat2_3F_EventScript_HouseNPC_23::
	msgbox RustboroCity_Flat2_3F_Text_HouseNPC_23, MSGBOX_NPC
	end

RustboroCity_Flat2_3F_Text_HouseNPC_23:
	.string "BILL is a genius. Without him, we'd still\n"
	.string "be carrying six POKéMON everywhere and\l"
	.string "nothing more.$"
