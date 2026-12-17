Route115_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route115_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Route115_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route115_OnFrame
	.byte 0

Route115_OnLoad:
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_115_WEST, AbnormalWeather_EventScript_PlaceTilesRoute115West
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_115_EAST, AbnormalWeather_EventScript_PlaceTilesRoute115East
	end

Route115_OnTransition:
	setflag FLAG_TEMP_13 @ the COLLECTOR only appears in his scene
	call_if_eq VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_HideMapNamePopup
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_115_WEST, AbnormalWeather_StartGroudonWeather
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_115_EAST, AbnormalWeather_StartGroudonWeather
	end

Route115_OnFrame:
	map_script_2 VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_EndEventAndCleanup_1
	.2byte 0

Route115_EventScript_Woman::
	msgbox Route115_Text_NeverKnowWhenCavePokemonWillAppear, MSGBOX_NPC
	end

Route115_EventScript_RouteSignRustboro::
	msgbox Route115_Text_RouteSignRustboro, MSGBOX_SIGN
	end

Route115_EventScript_MeteorFallsSign::
	msgbox Route115_Text_MeteorFallsSign, MSGBOX_SIGN
	end

Route115_EventScript_Timothy::
	trainerbattle_single TRAINER_TIMOTHY_1, Route115_Text_TimothyIntro, Route115_Text_TimothyDefeat, Route115_EventScript_RegisterTimothy
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route115_EventScript_RematchTimothy
	msgbox Route115_Text_TimothyPostBattle, MSGBOX_DEFAULT
	release
	end

Route115_EventScript_RegisterTimothy::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route115_Text_TimothyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_TIMOTHY_1
	release
	end

Route115_EventScript_RematchTimothy::
	trainerbattle_rematch TRAINER_TIMOTHY_1, Route115_Text_TimothyRematchIntro, Route115_Text_TimothyRematchDefeat
	msgbox Route115_Text_TimothyPostRematch, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Koichi::
	trainerbattle_single TRAINER_KOICHI, Route115_Text_KoichiIntro, Route115_Text_KoichiDefeat
	msgbox Route115_Text_KoichiPostBattle, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Nob::
	trainerbattle_single TRAINER_NOB_1, Route115_Text_NobIntro, Route115_Text_NobDefeat, Route115_EventScript_RegisterNob
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route115_EventScript_RematchNob
	msgbox Route115_Text_NobPostBattle, MSGBOX_DEFAULT
	release
	end

Route115_EventScript_RegisterNob::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route115_Text_NobRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_NOB_1
	release
	end

Route115_EventScript_RematchNob::
	trainerbattle_rematch TRAINER_NOB_1, Route115_Text_NobRematchIntro, Route115_Text_NobRematchDefeat
	msgbox Route115_Text_NobPostRematch, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Cyndy::
	trainerbattle_single TRAINER_CYNDY_1, Route115_Text_CyndyIntro, Route115_Text_CyndyDefeat, Route115_EventScript_RegisterCyndy
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route115_EventScript_RematchCyndy
	msgbox Route115_Text_CyndyPostBattle, MSGBOX_DEFAULT
	release
	end

Route115_EventScript_RegisterCyndy::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route115_Text_CyndyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_CYNDY_1
	release
	end

Route115_EventScript_RematchCyndy::
	trainerbattle_rematch TRAINER_CYNDY_1, Route115_Text_CyndyRematchIntro, Route115_Text_CyndyRematchDefeat
	msgbox Route115_Text_CyndyPostRematch, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Hector::
	trainerbattle_single TRAINER_HECTOR, Route115_Text_HectorIntro, Route115_Text_HectorDefeat
	msgbox Route115_Text_HectorPostBattle, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Kyra::
	trainerbattle_single TRAINER_KYRA, Route115_Text_KyraIntro, Route115_Text_KyraDefeat
	msgbox Route115_Text_KyraPostBattle, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Jaiden::
	trainerbattle_single TRAINER_JAIDEN, Route115_Text_JaidenIntro, Route115_Text_JaidenDefeat
	msgbox Route115_Text_JaidenPostBattle, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Alix::
	trainerbattle_single TRAINER_ALIX, Route115_Text_AlixIntro, Route115_Text_AlixDefeat
	msgbox Route115_Text_AlixPostBattle, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Helene::
	trainerbattle_single TRAINER_HELENE, Route115_Text_HeleneIntro, Route115_Text_HeleneDefeat
	msgbox Route115_Text_HelenePostBattle, MSGBOX_AUTOCLOSE
	end

Route115_EventScript_Marlene::
	trainerbattle_single TRAINER_MARLENE, Route115_Text_MarleneIntro, Route115_Text_MarleneDefeat
	msgbox Route115_Text_MarlenePostBattle, MSGBOX_AUTOCLOSE
	end

Route115_Text_NeverKnowWhenCavePokemonWillAppear:
	.string "Exploring a cave isn't like walking\n"
	.string "on a road.\p"
	.string "You never know when wild POKéMON will\n"
	.string "appear. It's full of suspense.$"

Route115_Text_RouteSignRustboro:
	.string "ROUTE 115\n"
	.string "{DOWN_ARROW} RUSTBORO CITY$"

Route115_Text_MeteorFallsSign:
	.string "METEOR FALLS\n"
	.string "FALLARBOR TOWN THROUGH HERE$"

@ ---------------------------------------------------------------- pink-slip COLLECTOR (Scenes row 83, src/pink_slip.c)
@ Once, on the first step onto ROUTE 115. FLAG_PINK_SLIP_DONE is set and saved BEFORE he walks up, and the game is saved
@ again when he leaves: resetting never gets the player a second try. He comes down x 22, then along y 78.
Route115_EventScript_PinkSlipTrigger::
	goto_if_set FLAG_PINK_SLIP_DONE, Route115_EventScript_PinkSlipNothing
	lockall
	setflag FLAG_PINK_SLIP_DONE
	call Route115_EventScript_PinkSlipAutosave
	getplayerxy VAR_0x8008, VAR_0x8009
	addobject LOCALID_ROUTE115_COLLECTOR
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorComesDown
	waitmovement 0
	call_if_eq VAR_0x8008, 17, Route115_EventScript_CollectorTo17
	call_if_eq VAR_0x8008, 18, Route115_EventScript_CollectorTo18
	call_if_eq VAR_0x8008, 19, Route115_EventScript_CollectorTo19
	call_if_eq VAR_0x8008, 20, Route115_EventScript_CollectorTo20
	call_if_eq VAR_0x8008, 21, Route115_EventScript_CollectorTo21
	call_if_eq VAR_0x8008, 23, Route115_EventScript_CollectorTo23
	waitmovement 0
	applymovement LOCALID_ROUTE115_COLLECTOR, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Route115_Text_PinkSlipOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route115_EventScript_PinkSlipNo
	closemessage
	setflag FLAG_PINK_SLIP_BATTLE
	trainerbattle_no_intro TRAINER_PINK_SLIP_COLLECTOR, Route115_Text_PinkSlipDefeat
	clearflag FLAG_PINK_SLIP_BATTLE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Route115_EventScript_PinkSlipLost
	msgbox Route115_Text_PinkSlipWon, MSGBOX_DEFAULT
Route115_EventScript_PinkSlipPick::
	message Route115_Text_PinkSlipWhich
	waitmessage
	dynmultichoice 16, 4, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, Route115_Text_Hitmonchan, Route115_Text_Hitmontop, Route115_Text_Hitmonlee
	call_if_eq VAR_RESULT, 0, Route115_EventScript_PickHitmonchan
	call_if_eq VAR_RESULT, 1, Route115_EventScript_PickHitmontop
	call_if_eq VAR_RESULT, 2, Route115_EventScript_PickHitmonlee
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	msgbox Route115_Text_PinkSlipConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route115_EventScript_PinkSlipPick
	givemon VAR_TEMP_TRANSFERRED_SPECIES, 15
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Route115_EventScript_PinkSlipToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Route115_EventScript_PinkSlipToPC
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	goto Route115_EventScript_PinkSlipLeave
	end

@ VAR_RESULT is changed to 3 so the next call_if_eq can't match.
Route115_EventScript_PickHitmonchan::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_HITMONCHAN
	setvar VAR_RESULT, 3
	return

Route115_EventScript_PickHitmontop::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_HITMONTOP
	setvar VAR_RESULT, 3
	return

Route115_EventScript_PickHitmonlee::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_HITMONLEE
	return

Route115_EventScript_PinkSlipToParty::
	call Route115_EventScript_PinkSlipReceived
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route115_EventScript_PinkSlipLeave
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Route115_EventScript_PinkSlipLeave
	end

Route115_EventScript_PinkSlipToPC::
	call Route115_EventScript_PinkSlipReceived
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route115_EventScript_PinkSlipSentToPC
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, PC_MON_CHOSEN
	special ChangePokemonNickname
Route115_EventScript_PinkSlipSentToPC::
	call Common_EventScript_TransferredToPC
	goto Route115_EventScript_PinkSlipLeave
	end

Route115_EventScript_PinkSlipReceived::
	playfanfare MUS_OBTAIN_ITEM
	message Route115_Text_PinkSlipReceived
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	return

@ No whiteout (FLAG_PINK_SLIP_BATTLE). The party is healed so the player isn't left standing with only fainted POKéMON.
Route115_EventScript_PinkSlipLost::
	special HealPlayerParty
	specialvar VAR_RESULT, PinkSlip_TakeRandomMon
	goto_if_eq VAR_RESULT, FALSE, Route115_EventScript_PinkSlipNothingToTake
	msgbox Route115_Text_PinkSlipLost, MSGBOX_DEFAULT
	goto Route115_EventScript_PinkSlipLeave
	end

Route115_EventScript_PinkSlipNothingToTake::
	msgbox Route115_Text_PinkSlipNothingToTake, MSGBOX_DEFAULT
	goto Route115_EventScript_PinkSlipLeave
	end

Route115_EventScript_PinkSlipNo::
	msgbox Route115_Text_PinkSlipNo, MSGBOX_DEFAULT
Route115_EventScript_PinkSlipLeave::
	closemessage
	call_if_eq VAR_0x8008, 17, Route115_EventScript_CollectorFrom17
	call_if_eq VAR_0x8008, 18, Route115_EventScript_CollectorFrom18
	call_if_eq VAR_0x8008, 19, Route115_EventScript_CollectorFrom19
	call_if_eq VAR_0x8008, 20, Route115_EventScript_CollectorFrom20
	call_if_eq VAR_0x8008, 21, Route115_EventScript_CollectorFrom21
	call_if_eq VAR_0x8008, 23, Route115_EventScript_CollectorFrom23
	waitmovement 0
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorGoesUp
	waitmovement 0
	removeobject LOCALID_ROUTE115_COLLECTOR
	call Route115_EventScript_PinkSlipAutosave
	releaseall
	end

Route115_EventScript_PinkSlipNothing::
	end

Route115_EventScript_PinkSlipAutosave::
	message gText_SavingDontTurnOff
	waitmessage
	callnative PinkSlip_Autosave
	playse SE_SAVE
	waitse
	closemessage
	return

Route115_EventScript_CollectorTo17::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorLeft5
	return

Route115_EventScript_CollectorFrom17::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorRight5
	return

Route115_EventScript_CollectorTo18::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorLeft4
	return

Route115_EventScript_CollectorFrom18::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorRight4
	return

Route115_EventScript_CollectorTo19::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorLeft3
	return

Route115_EventScript_CollectorFrom19::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorRight3
	return

Route115_EventScript_CollectorTo20::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorLeft2
	return

Route115_EventScript_CollectorFrom20::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorRight2
	return

Route115_EventScript_CollectorTo21::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorLeft1
	return

Route115_EventScript_CollectorFrom21::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorRight1
	return

Route115_EventScript_CollectorTo23::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorRight1
	return

Route115_EventScript_CollectorFrom23::
	applymovement LOCALID_ROUTE115_COLLECTOR, Route115_Movement_CollectorLeft1
	return

Route115_Movement_CollectorComesDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Route115_Movement_CollectorGoesUp:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Route115_Movement_CollectorLeft5:
	walk_left
Route115_Movement_CollectorLeft4:
	walk_left
Route115_Movement_CollectorLeft3:
	walk_left
Route115_Movement_CollectorLeft2:
	walk_left
Route115_Movement_CollectorLeft1:
	walk_left
	step_end

Route115_Movement_CollectorRight5:
	walk_right
Route115_Movement_CollectorRight4:
	walk_right
Route115_Movement_CollectorRight3:
	walk_right
Route115_Movement_CollectorRight2:
	walk_right
Route115_Movement_CollectorRight1:
	walk_right
	step_end

@ Story dialogue 3819-3822. PinkSlipDefeat, Which, Confirm and NothingToTake aren't in the sheet (Claude drafts).
Route115_Text_PinkSlipOffer:
	.string "COLLECTOR: Nice POKéMON you've got\n"
	.string "there.\p"
	.string "How about a pink slip battle?\n"
	.string "Winner takes one of the loser's\l"
	.string "POKéMON.$"

Route115_Text_PinkSlipNo:
	.string "COLLECTOR: Suit yourself.\n"
	.string "You won't get another chance.$"

Route115_Text_PinkSlipDefeat:
	.string "My collection…$"

Route115_Text_PinkSlipWon:
	.string "COLLECTOR: Ugh… A deal's a deal.\n"
	.string "Go on, pick one.$"

Route115_Text_PinkSlipWhich:
	.string "Which POKéMON will you take?$"

Route115_Text_PinkSlipConfirm:
	.string "Take {STR_VAR_1}?$"

Route115_Text_PinkSlipReceived:
	.string "{PLAYER} received {STR_VAR_1}!$"

Route115_Text_PinkSlipLost:
	.string "COLLECTOR: Ha! I'll be taking this\n"
	.string "one.\p"
	.string "{PLAYER} handed over {STR_VAR_1}…$"

Route115_Text_PinkSlipNothingToTake:
	.string "COLLECTOR: …You've got nothing I can\n"
	.string "take. Forget it.$"

Route115_Text_Hitmonchan:
	.string "HITMONCHAN$"

Route115_Text_Hitmontop:
	.string "HITMONTOP$"

Route115_Text_Hitmonlee:
	.string "HITMONLEE$"
