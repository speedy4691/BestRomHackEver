RustboroCity_House2_MapScripts::
	.byte 0

RustboroCity_House2_EventScript_PokefanF::
	msgbox RustboroCity_House2_Text_TrainerSchoolExcellent, MSGBOX_NPC
	end

RustboroCity_House2_EventScript_LittleGirl::
	msgbox RustboroCity_House2_Text_RoxanneKnowsALot, MSGBOX_NPC
	end

RustboroCity_House2_Text_TrainerSchoolExcellent:
	.string "The TRAINER'S SCHOOL is excellent.\p"
	.string "If you study there, you could even\n"
	.string "become a GYM LEADER.$"

RustboroCity_House2_Text_RoxanneKnowsALot:
	.string "ROXANNE, the GYM LEADER, really knows\n"
	.string "a lot about POKéMON.\p"
	.string "She's really strong, too!$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_House2_EventScript_HouseNPC_03::
	msgbox RustboroCity_House2_Text_HouseNPC_03, MSGBOX_NPC
	end

RustboroCity_House2_Text_HouseNPC_03:
	.string "My son applied to the trainer school\n"
	.string "three times.\p"
	.string "Turns out talent isn't enough. You need\n"
	.string "a parent with a DEVON CORP badge.$"

RustboroCity_House2_EventScript_HouseNPC_10::
	msgbox RustboroCity_House2_Text_HouseNPC_10, MSGBOX_NPC
	end

RustboroCity_House2_Text_HouseNPC_10:
	.string "My daughter wants to be a GYM LEADER\n"
	.string "someday.\p"
	.string "I told her to study hard and get into\n"
	.string "the trainer school. That's the only way\l"
	.string "now.$"
