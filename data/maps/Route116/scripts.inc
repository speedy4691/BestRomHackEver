@ Scenes row 80: ROUTE 116 is clear-cut for the DEVON CORP hyper train (no grass, TRAINERS, items or
@ BERRIES, no RUSTURF TUNNEL). The LUMBERJACK who cleared it lives near RUSTBORO (Route116_LumberjacksHouse).
@ The map has a smashed piece of track by the tunnel portal. Once FLAG_HYPER_TRAIN_MAUVILLE_OPEN is set it's drawn
@ whole and the crew and bystanders are gone.
Route116_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route116_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route116_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route116_OnFrame
	.byte 0

Route116_OnTransition:
	call_if_eq VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_HideMapNamePopup
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_116_NORTH, AbnormalWeather_StartGroudonWeather
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_116_SOUTH, AbnormalWeather_StartGroudonWeather
	end

Route116_OnLoad:
	call_if_set FLAG_HYPER_TRAIN_MAUVILLE_OPEN, Route116_EventScript_DrawRepairedTrack
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_116_NORTH, AbnormalWeather_EventScript_PlaceTilesRoute116North
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_116_SOUTH, AbnormalWeather_EventScript_PlaceTilesRoute116South
	end

Route116_OnFrame:
	map_script_2 VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_EndEventAndCleanup_1
	.2byte 0

@ Phase 2: `call` this from the later story scene (point still to be decided). ROUTE 116 already cleared: the crew
@ has finished, so the line opens. Not cleared yet: the crew finishes on the spot when the player wins the fight.
Common_EventScript_HyperTrainRepairPoint::
	setflag FLAG_HYPER_TRAIN_REPAIR_POINT
	call_if_set FLAG_ROUTE116_LOUDRED_CLEARED, Common_EventScript_OpenMauvilleLine
	return

Common_EventScript_OpenMauvilleLine::
	setflag FLAG_HYPER_TRAIN_MAUVILLE_OPEN
	return

Route116_EventScript_DrawRepairedTrack::
	setmetatile 33, 17, 0x3D4, TRUE
	setmetatile 33, 18, 0x277, TRUE
	setmetatile 33, 19, 0x282, TRUE
	setmetatile 33, 20, 0x28C, TRUE
	setmetatile 33, 21, 0x291, TRUE
	setmetatile 34, 17, 0x3D3, TRUE
	setmetatile 34, 18, 0x276, TRUE
	setmetatile 34, 19, 0x281, TRUE
	setmetatile 34, 20, 0x28B, TRUE
	setmetatile 34, 21, 0x290, TRUE
	setmetatile 35, 17, 0x3D4, TRUE
	setmetatile 35, 18, 0x277, TRUE
	setmetatile 35, 19, 0x282, TRUE
	setmetatile 35, 20, 0x28C, TRUE
	setmetatile 35, 21, 0x291, TRUE
	setmetatile 36, 17, 0x3D3, TRUE
	setmetatile 36, 18, 0x276, TRUE
	setmetatile 36, 19, 0x281, TRUE
	setmetatile 36, 20, 0x28B, TRUE
	setmetatile 36, 21, 0x290, TRUE
	setmetatile 37, 17, 0x3D4, TRUE
	setmetatile 37, 18, 0x277, TRUE
	setmetatile 37, 19, 0x282, TRUE
	setmetatile 37, 20, 0x28C, TRUE
	setmetatile 37, 21, 0x291, TRUE
	setmetatile 33, 22, METATILE_General_Grass, FALSE
	setmetatile 38, 23, METATILE_General_Grass, FALSE
	return

Route116_EventScript_Whismur1::
	lock
	faceplayer
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	waitmoncry
	setwildbattle SPECIES_WHISMUR, 14
	callnative RedEyed_SetWildLeadRedEyed
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Route116_EventScript_RedEyedStays
	setflag FLAG_HIDE_ROUTE116_WHISMUR_1
	removeobject LOCALID_ROUTE116_WHISMUR_1
	goto Route116_EventScript_CheckTrackCleared
	end

Route116_EventScript_Whismur2::
	lock
	faceplayer
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	waitmoncry
	setwildbattle SPECIES_WHISMUR, 14
	callnative RedEyed_SetWildLeadRedEyed
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Route116_EventScript_RedEyedStays
	setflag FLAG_HIDE_ROUTE116_WHISMUR_2
	removeobject LOCALID_ROUTE116_WHISMUR_2
	goto Route116_EventScript_CheckTrackCleared
	end

Route116_EventScript_Loudred::
	lock
	faceplayer
	playmoncry SPECIES_LOUDRED, CRY_MODE_NORMAL
	waitmoncry
	setwildbattle SPECIES_LOUDRED, 20
	callnative RedEyed_SetWildLeadRedEyed
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Route116_EventScript_RedEyedStays
	setflag FLAG_HIDE_ROUTE116_LOUDRED
	removeobject LOCALID_ROUTE116_LOUDRED
	goto Route116_EventScript_CheckTrackCleared
	end

Route116_EventScript_RedEyedStays::
	release
	end

@ After each win: all three have to be gone.
Route116_EventScript_CheckTrackCleared::
	goto_if_unset FLAG_HIDE_ROUTE116_WHISMUR_1, Route116_EventScript_RedEyedStays
	goto_if_unset FLAG_HIDE_ROUTE116_WHISMUR_2, Route116_EventScript_RedEyedStays
	goto_if_unset FLAG_HIDE_ROUTE116_LOUDRED, Route116_EventScript_RedEyedStays
	setflag FLAG_ROUTE116_LOUDRED_CLEARED
	delay 30
	msgbox gText_AddedNoteToNotebook, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_CLUE_ROUTE116_TRACKS
	delay 20
	goto_if_set FLAG_HYPER_TRAIN_REPAIR_POINT, Route116_EventScript_InstantRepair
	callnative Route116_CrewWalkUp @ src/route116_crew.c
	waitmovement LOCALID_ROUTE116_CREW
	waitmovement LOCALID_ROUTE116_EXECUTIVE
	waitmovement LOCALID_ROUTE116_CREW_3
	callnative Route116_FaceEmployee
	waitmovement LOCALID_PLAYER
	msgbox Route116_Text_CrewThanks, MSGBOX_DEFAULT
	closemessage
	callnative Route116_ExecutiveFacesCrew
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_ROUTE116_EXECUTIVE
	msgbox Route116_Text_CrewExecutive, MSGBOX_DEFAULT
	closemessage
	release
	end

@ The player may be standing in the gap (y 19-21), so they walk out before the track is drawn over it.
Route116_EventScript_InstantRepair::
	applymovement LOCALID_ROUTE116_CREW, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route116_Text_CrewFinishing, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 19, Route116_EventScript_LeaveGap19
	call_if_eq VAR_0x8005, 20, Route116_EventScript_LeaveGap20
	call_if_eq VAR_0x8005, 21, Route116_EventScript_LeaveGap21
	fadescreen FADE_TO_BLACK
	playse SE_M_STRENGTH
	waitse
	call Route116_EventScript_DrawRepairedTrack
	special DrawWholeMapView
	call Common_EventScript_OpenMauvilleLine
	fadescreen FADE_FROM_BLACK
	msgbox Route116_Text_LineOpen, MSGBOX_DEFAULT
	closemessage
	release
	end

Route116_EventScript_LeaveGap19::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
Route116_EventScript_LeaveGap20::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
Route116_EventScript_LeaveGap21::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	return

Route116_EventScript_CrewEmployee::
	lock
	faceplayer
	goto_if_set FLAG_HYPER_TRAIN_MAUVILLE_OPEN, Route116_EventScript_CrewEmployeeOpen
	goto_if_set FLAG_ROUTE116_LOUDRED_CLEARED, Route116_EventScript_CrewEmployeeCleared
	msgbox Route116_Text_CrewCantGetNear, MSGBOX_DEFAULT
	release
	end

Route116_EventScript_CrewEmployeeCleared::
	msgbox Route116_Text_CrewThanks, MSGBOX_DEFAULT
	release
	end

Route116_EventScript_CrewEmployeeOpen::
	msgbox Route116_Text_LineOpen, MSGBOX_DEFAULT
	release
	end

Route116_EventScript_CrewExecutive::
	goto_if_set FLAG_ROUTE116_LOUDRED_CLEARED, Route116_EventScript_CrewExecutiveCleared
	msgbox Route116_Text_CrewExecutiveNightmare, MSGBOX_NPC
	end

@ He keeps facing the crew, not the player.
Route116_EventScript_CrewExecutiveCleared::
	lock
	msgbox Route116_Text_CrewExecutive, MSGBOX_DEFAULT
	release
	end

Route116_EventScript_Bystander1::
	lock
	faceplayer
	goto_if_set FLAG_ROUTE116_LOUDRED_CLEARED, Route116_EventScript_Bystander1Cleared
	msgbox Route116_Text_Bystander1, MSGBOX_DEFAULT
	release
	end

Route116_EventScript_Bystander1Cleared::
	msgbox Route116_Text_Bystander1Cleared, MSGBOX_DEFAULT
	release
	end

Route116_EventScript_Bystander2::
	msgbox Route116_Text_Bystander2, MSGBOX_NPC
	end

Route116_EventScript_RouteSignRustboro::
	msgbox Route116_Text_RouteSignRustboro, MSGBOX_SIGN
	end

Route116_EventScript_TrainerTipsBToStopEvolution::
	msgbox Route116_Text_TrainerTipsBToStopEvolution, MSGBOX_SIGN
	end

Route116_EventScript_TrainerTipsBagHasPockets::
	msgbox Route116_Text_TrainerTipsBagHasPockets, MSGBOX_SIGN
	end

@ Story dialogue 3806-3812.
Route116_Text_Bystander1:
	.string "Those POKéMON came out of nowhere and\n"
	.string "started tearing up the tracks!\p"
	.string "Why would they go after the train?$"

Route116_Text_Bystander2:
	.string "I take the hyper train to MAUVILLE\n"
	.string "every day.\p"
	.string "What am I supposed to do now?$"

Route116_Text_Bystander1Cleared:
	.string "Did you see their eyes?\n"
	.string "Glowing red…\p"
	.string "I heard it's some kind of sickness.$"

Route116_Text_CrewCantGetNear:
	.string "We can't get near the track with those\n"
	.string "POKéMON going wild!\p"
	.string "Can you do something about them?$"

Route116_Text_CrewThanks:
	.string "Thanks! Now we can start cleaning this\n"
	.string "up.\p"
	.string "It's going to take a while, though.$"

@ Story dialogue 3862.
Route116_Text_CrewExecutiveNightmare:
	.string "What a nightmare.$"

Route116_Text_CrewExecutive:
	.string "Every hour this line is down costs\n"
	.string "DEVON CORP a fortune.\p"
	.string "Get it running. Now.$"

Route116_Text_CrewFinishing:
	.string "With those POKéMON gone, we can\n"
	.string "finally finish!\p"
	.string "…$"

Route116_Text_LineOpen:
	.string "All done! The line to MAUVILLE is open\n"
	.string "again.$"

Route116_Text_RouteSignRustboro:
	.string "ROUTE 116\n"
	.string "{LEFT_ARROW} RUSTBORO CITY$"

Route116_Text_TrainerTipsBToStopEvolution:
	.string "TRAINER TIPS\p"
	.string "If you want to stop a POKéMON from\n"
	.string "evolving, press the B Button while it\l"
	.string "is trying to evolve.\l"
	.string "The startled POKéMON will stop.\p"
	.string "This is called an evolution cancel.$"

Route116_Text_TrainerTipsBagHasPockets:
	.string "TRAINER TIPS\p"
	.string "Your BAG has several POCKETS.\p"
	.string "Items you obtain are automatically\n"
	.string "placed in the appropriate POCKETS.\p"
	.string "No TRAINER can afford to be without\n"
	.string "a BAG of their own.$"
