EventScript_PC::
	lockall
	setvar VAR_0x8004, PC_LOCATION_OTHER
	special DoPCTurnOnEffect
	playse SE_PC_ON
	msgbox Text_BootUpPC, MSGBOX_DEFAULT
	goto EventScript_PCMainMenu
	end

EventScript_PCMainMenu::
	message gText_WhichPCShouldBeAccessed
	waitmessage
	special ScriptMenu_CreatePCMultichoice
	goto EventScript_AccessPC
	end

@ The menu's lines depend on the story (HALL OF FAME, MESSAGES), so the line picked is turned into a PC_MENU_* first.
EventScript_AccessPC::
	specialvar VAR_RESULT, GetPCMenuChoice
	switch VAR_RESULT
	case PC_MENU_STORAGE, EventScript_AccessPokemonStorage
	case PC_MENU_PLAYERS_PC, EventScript_AccessPlayersPC
	case PC_MENU_HALL_OF_FAME, EventScript_AccessHallOfFame
	case PC_MENU_MESSAGES, EventScript_AccessPCMessages
	case PC_MENU_LOG_OFF, EventScript_TurnOffPC
	end

@ Scenes row 89 (src/pc_messages.c).
EventScript_AccessPCMessages::
	playse SE_PC_LOGIN
	message Text_WhichPCMessage
	waitmessage
	callnative PCMessages_BuildList
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, EventScript_PCMainMenu
	callnative PCMessages_Show
	waitmessage
	waitbuttonpress
	goto EventScript_AccessPCMessages
	end

EventScript_AccessPlayersPC::
	playse SE_PC_LOGIN
	msgbox gText_AccessedPlayersPC, MSGBOX_DEFAULT
	special PlayerPC
	goto EventScript_PCMainMenu
	end

@ Core #38: BILL's PC drains deposited POKeMON's EXP toward their next level. Warn every time; No goes back.
EventScript_AccessPokemonStorage::
	msgbox Text_PCExpDrainWarning, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_PCMainMenu
	setflag FLAG_PC_EXP_DRAIN
	playse SE_PC_LOGIN
	call_if_unset FLAG_SYS_PC_LANETTE, EventScript_AccessSomeonesPC
	call_if_set FLAG_SYS_PC_LANETTE, EventScript_AccessLanettesPC
	msgbox gText_StorageSystemOpened, MSGBOX_DEFAULT
	special ShowPokemonStorageSystemPC
	goto EventScript_PCMainMenu
	end

EventScript_AccessSomeonesPC::
	msgbox gText_AccessedSomeonesPC, MSGBOX_DEFAULT
	return

EventScript_AccessLanettesPC::
#if IS_FRLG
	msgbox gText_AccessedBillsPC, MSGBOX_DEFAULT
#else
	msgbox gText_AccessedLanettesPC, MSGBOX_DEFAULT
#endif
	return

EventScript_TurnOffPC::
	setvar VAR_0x8004, PC_LOCATION_OTHER
	playse SE_PC_OFF
	special DoPCTurnOffEffect
	callnative PCMessages_RunAfterScript
	releaseall
	end

EventScript_AccessHallOfFame::
	goto_if_unset FLAG_SYS_GAME_CLEAR, EventScript_TurnOffPC
	playse SE_PC_LOGIN
	special AccessHallOfFamePC
	goto EventScript_AccessPC
	end

@ Mom's BOX LINK prototype has no EXP drain and no warning.
EventScript_AccessPokemonBoxLink::
	clearflag FLAG_PC_EXP_DRAIN
	playse SE_PC_LOGIN
	msgbox gText_StorageSystemOpened, MSGBOX_DEFAULT
	special ShowPokemonStorageSystemPC
	goto EventScript_TurnOffPC
	end

Text_PCExpDrainWarning:
	.string "Any POKéMON you store in BILL's PC\n"
	.string "will lose the EXP it has built up\l"
	.string "toward its next level.\p"
	.string "Is that okay?$"

Text_WhichPCMessage:
	.string "Which message would you like to read?$"
