RustboroCity_House7_MapScripts::
	.byte 0

@ Was the CUTTER's house; a normal NPC house now (Scenes row 92 (6)). Story dialogue 3878-3879.
RustboroCity_House7_EventScript_Man::
	msgbox RustboroCity_House7_Text_Man, MSGBOX_NPC
	end

RustboroCity_House7_EventScript_Lass::
	msgbox RustboroCity_House7_Text_Lass, MSGBOX_NPC
	end

RustboroCity_House7_Text_Man:
	.string "I run the night shift at the RARE\n"
	.string "CANDY factory.\p"
	.string "The machines never stop. I can hear\n"
	.string "them humming from here.$"

RustboroCity_House7_Text_Lass:
	.string "My mom says there used to be a tree on\n"
	.string "every street in RUSTBORO.\p"
	.string "Now we have one, in a pot, by the\n"
	.string "window.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_House7_EventScript_HouseNPC_15::
	msgbox RustboroCity_House7_Text_HouseNPC_15, MSGBOX_NPC
	end

RustboroCity_House7_Text_HouseNPC_15:
	.string "I used to forage BERRIES on ROUTE 116\n"
	.string "before they cut the forest down.\p"
	.string "Now the only BERRIES in town are in\n"
	.string "that rich lady's garden.$"

RustboroCity_House7_EventScript_HouseNPC_17::
	msgbox RustboroCity_House7_Text_HouseNPC_17, MSGBOX_NPC
	end

RustboroCity_House7_Text_HouseNPC_17:
	.string "Six out of ten people in HOENN work for\n"
	.string "DEVON CORP.\p"
	.string "The other four just wish they did.$"
