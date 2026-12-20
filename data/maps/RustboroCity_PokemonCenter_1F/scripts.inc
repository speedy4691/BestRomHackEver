RustboroCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

RustboroCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_RUSTBORO_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

RustboroCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_RUSTBORO_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Story dialogue 3875-3877 (Scenes row 92 (7)).
RustboroCity_PokemonCenter_1F_EventScript_Man::
	msgbox RustboroCity_PokemonCenter_1F_Text_Man, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Boy::
	msgbox RustboroCity_PokemonCenter_1F_Text_Boy, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Girl::
	msgbox RustboroCity_PokemonCenter_1F_Text_Girl, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_Text_Man:
	.string "I left my whole team in BILL's PC for\n"
	.string "a month.\p"
	.string "When I took them out, they'd all lost\n"
	.string "a little EXP.\p"
	.string "That's normal, right? Nobody else\n"
	.string "seems to mind.$"

RustboroCity_PokemonCenter_1F_Text_Boy:
	.string "This POKéMON CENTER isn't run by\n"
	.string "DEVON CORP, you know.\p"
	.string "It's one of the only places in town\n"
	.string "that isn't.$"

RustboroCity_PokemonCenter_1F_Text_Girl:
	.string "Where does the PC actually keep your\n"
	.string "POKéMON?\p"
	.string "My brother says it's a giant room full\n"
	.string "of servers under DEVON HQ.$"

