RustboroCity_CuttersHouse_MapScripts::
	.byte 0

@ HM CUT now comes from the LUMBERJACK on ROUTE 116 (Scenes row 82). New line: Claude draft.
RustboroCity_CuttersHouse_EventScript_Cutter::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_CUT, RustboroCity_CuttersHouse_EventScript_ExplainCut
	msgbox RustboroCity_CuttersHouse_Text_AskLumberjack, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_ExplainCut::
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_Lass::
	msgbox RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_AskLumberjack:
	.string "I cut down a few trees for the city\n"
	.string "back in the day.\p"
	.string "But the LUMBERJACK out on ROUTE 116?\n"
	.string "He cleared a whole forest!\p"
	.string "If it's CUT you want, go and see him.$"

RustboroCity_CuttersHouse_Text_ExplainCut:
	.string "That HIDDEN MACHINE, or HM for\n"
	.string "short, is CUT.\p"
	.string "An HM move is one that can be used\n"
	.string "by POKéMON outside of battle.\p"
	.string "Any POKéMON that's learned CUT can\n"
	.string "chop down thin trees if the TRAINER\l"
	.string "has earned the STONE BADGE.\p"
	.string "And, unlike a TM, an HM can be used\n"
	.string "more than once.$"

RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
	.string "When they were expanding the city of\n"
	.string "RUSTBORO, my dad helped out.\p"
	.string "He made his POKéMON use CUT to clear\n"
	.string "the land of trees.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_CuttersHouse_EventScript_HouseNPC_15::
	msgbox RustboroCity_CuttersHouse_Text_HouseNPC_15, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_HouseNPC_15:
	.string "I used to forage BERRIES on ROUTE 116\n"
	.string "before they cut the forest down.\p"
	.string "Now the only BERRIES in town are in\n"
	.string "that rich lady's garden.$"

RustboroCity_CuttersHouse_EventScript_HouseNPC_17::
	msgbox RustboroCity_CuttersHouse_Text_HouseNPC_17, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_HouseNPC_17:
	.string "Six out of ten people in HOENN work for\n"
	.string "DEVON CORP.\p"
	.string "The other four just wish they did.$"
