RustboroCity_House4_MapScripts::
	.byte 0

@ The oldest house in town (Story dialogue 3855).
RustboroCity_House4_EventScript_OldMan::
	msgbox RustboroCity_House4_Text_OldMan, MSGBOX_NPC
	end

RustboroCity_House4_Text_OldMan:
	.string "I've lived here since before the first\n"
	.string "DEVON CORP tower went up.\p"
	.string "The neighbors come and go. I stay.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_House4_EventScript_HouseNPC_05::
	msgbox RustboroCity_House4_Text_HouseNPC_05, MSGBOX_NPC
	end

RustboroCity_House4_Text_HouseNPC_05:
	.string "When I was young, RUSTBORO was a quiet\n"
	.string "little town with a stone GYM.\p"
	.string "Now look at it. I can't even see the sky\n"
	.string "from my window.$"

RustboroCity_House4_EventScript_HouseNPC_14::
	msgbox RustboroCity_House4_Text_HouseNPC_14, MSGBOX_NPC
	end

RustboroCity_House4_Text_HouseNPC_14:
	.string "Nobody in RUSTBORO trains outside\n"
	.string "anymore.\p"
	.string "The kids all battle in the school\n"
	.string "courtyard, and everyone else just\l"
	.string "watches.$"
