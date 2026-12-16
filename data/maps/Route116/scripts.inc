@ Scenes row 80: ROUTE 116 is clear-cut for the DEVON CORP hyper train (no grass, no TRAINERS, no RUSTURF TUNNEL).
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
	setmetatile 33, 3, 0x26B, TRUE
	setmetatile 33, 4, 0x277, TRUE
	setmetatile 33, 5, 0x282, TRUE
	setmetatile 33, 6, 0x28C, TRUE
	setmetatile 33, 7, 0x291, TRUE
	setmetatile 34, 3, 0x26A, TRUE
	setmetatile 34, 4, 0x276, TRUE
	setmetatile 34, 5, 0x281, TRUE
	setmetatile 34, 6, 0x28B, TRUE
	setmetatile 34, 7, 0x290, TRUE
	setmetatile 35, 3, 0x26B, TRUE
	setmetatile 35, 4, 0x277, TRUE
	setmetatile 35, 5, 0x282, TRUE
	setmetatile 35, 6, 0x28C, TRUE
	setmetatile 35, 7, 0x291, TRUE
	setmetatile 36, 3, 0x26A, TRUE
	setmetatile 36, 4, 0x276, TRUE
	setmetatile 36, 5, 0x281, TRUE
	setmetatile 36, 6, 0x28B, TRUE
	setmetatile 36, 7, 0x290, TRUE
	setmetatile 37, 3, 0x26B, TRUE
	setmetatile 37, 4, 0x277, TRUE
	setmetatile 37, 5, 0x282, TRUE
	setmetatile 37, 6, 0x28C, TRUE
	setmetatile 37, 7, 0x291, TRUE
	setmetatile 33, 8, METATILE_General_Grass, FALSE
	setmetatile 38, 9, METATILE_General_Grass, FALSE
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
	applymovement LOCALID_ROUTE116_CREW, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_HYPER_TRAIN_REPAIR_POINT, Route116_EventScript_InstantRepair
	msgbox Route116_Text_CrewThanks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE116_EXECUTIVE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route116_Text_CrewExecutive, MSGBOX_DEFAULT
	closemessage
	release
	end

@ The player may be standing in the gap (y 5-7), so they walk out before the track is drawn over it.
Route116_EventScript_InstantRepair::
	msgbox Route116_Text_CrewFinishing, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 5, Route116_EventScript_LeaveGap5
	call_if_eq VAR_0x8005, 6, Route116_EventScript_LeaveGap6
	call_if_eq VAR_0x8005, 7, Route116_EventScript_LeaveGap7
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

Route116_EventScript_LeaveGap5::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
Route116_EventScript_LeaveGap6::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
Route116_EventScript_LeaveGap7::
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
	msgbox Route116_Text_CrewExecutive, MSGBOX_NPC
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
	.string "Thanks! Now we can start cleaning\n"
	.string "this up.\p"
	.string "It's going to take a while, though.$"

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
