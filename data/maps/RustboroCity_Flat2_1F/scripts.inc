RustboroCity_Flat2_1F_MapScripts::
	.byte 0

RustboroCity_Flat2_1F_EventScript_OldWoman::
	msgbox RustboroCity_Flat2_1F_Text_DevonWorkersLiveHere, MSGBOX_NPC
	end

RustboroCity_Flat2_1F_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox RustboroCity_Flat2_1F_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

RustboroCity_Flat2_1F_Text_DevonWorkersLiveHere:
	.string "DEVON CORPORATION's workers live in\n"
	.string "this building.$"

RustboroCity_Flat2_1F_Text_Skitty:
	.string "SKITTY: Gyaaaah!$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_Flat2_1F_EventScript_HouseNPC_01::
	msgbox RustboroCity_Flat2_1F_Text_HouseNPC_01, MSGBOX_NPC
	end

RustboroCity_Flat2_1F_Text_HouseNPC_01:
	.string "I've worked at DEVON CORP for twenty\n"
	.string "years.\p"
	.string "My dad worked there too. Pretty sure my\n"
	.string "kids will as well.$"

RustboroCity_Flat2_1F_EventScript_HouseNPC_24::
	msgbox RustboroCity_Flat2_1F_Text_HouseNPC_24, MSGBOX_NPC
	end

RustboroCity_Flat2_1F_Text_HouseNPC_24:
	.string "I work night shifts at the hyper train\n"
	.string "control room.\p"
	.string "Lately there've been a lot of strange\n"
	.string "alarms on the ROUTE 116 line…$"
