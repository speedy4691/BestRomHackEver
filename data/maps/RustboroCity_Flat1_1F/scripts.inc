RustboroCity_Flat1_1F_MapScripts::
	.byte 0

RustboroCity_Flat1_1F_EventScript_Man::
	msgbox RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_EventScript_Woman::
	msgbox RustboroCity_Flat1_1F_Text_PokemonStrange, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility:
	.string "Every POKéMON has a special ability\n"
	.string "that it can use.$"

RustboroCity_Flat1_1F_Text_PokemonStrange:
	.string "POKéMON are such strange creatures.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_Flat1_1F_EventScript_HouseNPC_13::
	msgbox RustboroCity_Flat1_1F_Text_HouseNPC_13, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_HouseNPC_13:
	.string "I'm saving up for an apartment in the\n"
	.string "DEVON owners' neighborhood.\p"
	.string "At this rate I'll be ready in… three\n"
	.string "hundred years.$"

RustboroCity_Flat1_1F_EventScript_HouseNPC_20::
	msgbox RustboroCity_Flat1_1F_Text_HouseNPC_20, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_HouseNPC_20:
	.string "I tap my TRAINER CARD at the station\n"
	.string "every morning.\p"
	.string "It's so convenient. I don't even have to\n"
	.string "think about it.$"
