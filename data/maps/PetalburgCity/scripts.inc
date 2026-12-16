PetalburgCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_OnFrame
	.byte 0

PetalburgCity_OnTransition:
	setflag FLAG_VISITED_PETALBURG_CITY
	call_if_eq VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_DisableMapNameAndMusic
	call_if_eq VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_DisableMapNameAndMusic
	call_if_eq VAR_PETALBURG_GYM_STATE, 8, PetalburgCity_EventScript_SetGymDoorsUnlocked
	end

PetalburgCity_EventScript_DisableMapNameAndMusic::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_FOLLOW_ME
	return

PetalburgCity_EventScript_SetGymDoorsUnlocked::
	setvar VAR_PETALBURG_GYM_STATE, 7
	return

PetalburgCity_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_WallyTutorial
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_WalkToWallyHouse
	.2byte 0

PetalburgCity_EventScript_WallyTutorial::
	lockall
	special SavePlayerParty
	special LoadWallyZigzagoon
	applymovement LOCALID_PETALBURG_WALLY, PetalburgCity_Movement_WallyTutorialWally
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WallyTutorialPlayer
	waitmovement 0
	msgbox Route102_Text_WatchMeCatchPokemon, MSGBOX_DEFAULT
	special StartWallyTutorialBattle
	msgbox Route102_Text_WallyIDidIt, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_WALLY, Common_Movement_WalkInPlaceFasterLeft, MAP_PETALBURG_CITY
	waitmovement LOCALID_PETALBURG_WALLY, MAP_PETALBURG_CITY
	msgbox Route102_Text_LetsGoBack, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_PETALBURG_CITY_STATE, 3
	fadedefaultbgm
	clearflag FLAG_DONT_TRANSITION_MUSIC
	special LoadPlayerParty
	setvar VAR_PETALBURG_GYM_STATE, 1
	warp MAP_PETALBURG_CITY_GYM, 4, 108
	waitstate
	releaseall
	end

PetalburgCity_EventScript_WalkToWallyHouse::
	lockall
	setflag FLAG_HIDE_MAP_NAME_POPUP
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WalkToWallyHouseWallysDad
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WalkToWallyHousePlayer
	waitmovement 0
	setvar VAR_0x8004, 7
	setvar VAR_0x8005, 5
	opendoor VAR_0x8004, VAR_0x8005
	waitdooranim
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WalkInsideHouseWallysDad
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WalkInsideHousePlayer
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD
	hideobjectat LOCALID_PLAYER, MAP_PETALBURG_CITY
	closedoor VAR_0x8004, VAR_0x8005
	waitdooranim
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	fadedefaultbgm
	clearflag FLAG_DONT_TRANSITION_MUSIC
	warp MAP_PETALBURG_CITY_WALLYS_HOUSE, 2, 4
	waitstate
	releaseall
	end

PetalburgCity_EventScript_Boy::
	lock
	faceplayer
	msgbox PetalburgCity_Text_WaterReflection, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PetalburgCity_EventScript_WallysMom::
	msgbox PetalburgCity_Text_WhereIsWally, MSGBOX_NPC
	end

PetalburgCity_Movement_WalkToWallyHousePlayer:
	delay_8
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkInsideHousePlayer:
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkToWallyHouseWallysDad:
	delay_8
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkInsideHouseWallysDad:
	walk_up
	set_invisible
	step_end

PetalburgCity_Movement_WallyTutorialPlayer:
	delay_8
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

PetalburgCity_Movement_WallyTutorialWally:
	delay_8
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

PetalburgCity_EventScript_GymSign::
	msgbox PetalburgCity_Text_GymSign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_CitySign::
	msgbox PetalburgCity_Text_CitySign, MSGBOX_SIGN
	end

@ "N4" on Chase's Petalburg map: talks about the weather (red herring for the red-eyed POKéMON).
PetalburgCity_EventScript_Gentleman::
	msgbox PetalburgCity_Text_StormingOnRoute104, MSGBOX_NPC
	end

PetalburgCity_EventScript_WallyHouseSign::
	msgbox PetalburgCity_Text_WallyHouseSign, MSGBOX_SIGN
	end

@ Scenes 60 (2): the vanilla GYM-tour boy (LOCALID_GYM_BOY) and his scene were deleted.
PetalburgCity_EventScript_Scott0::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 0
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 10
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott1::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 1
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 11
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott2::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 2
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 12
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott3::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 3
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 13
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott::
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottStartWalkLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_SCOTT_STATE, 1
	msgbox PetalburgCity_Text_AreYouATrainer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_WellMaybeNot, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_ImLookingForTalentedTrainers, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_ScottExit0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_ScottExit1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_ScottExit2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_ScottExit3
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	removeobject LOCALID_PETALBURG_SCOTT
	releaseall
	end

PetalburgCity_EventScript_ScottExit0::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit0
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit1::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit1
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit1
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit2::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit2
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit2
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit3::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit3
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit3
	waitmovement 0
	return

PetalburgCity_Movement_ScottStartWalkLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottApproachPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottExit0:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit0:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit1:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit1:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit2:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit3:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit3:
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Text_WhereIsWally:
	.string "Where has our WALLY gone?\p"
	.string "We have to leave for VERDANTURF TOWN\n"
	.string "very soon…$"

PetalburgCity_Text_WaterReflection:
	.string "My face is reflected in the water.\p"
	.string "It's a shining grin full of hope…\p"
	.string "Or it could be a look of somber silence\n"
	.string "struggling with fear…\p"
	.string "What do you see reflected in your face?$"

PetalburgCity_Text_FullPartyExplanation:
	.string "Let's say you have six POKéMON.\n"
	.string "If you catch another one…\p"
	.string "It is automatically sent to a STORAGE\n"
	.string "BOX over a PC connection.$"

@ Story dialogue 3700.
PetalburgCity_Text_GymSign:
	.string "PETALBURG CITY POKéMON GYM\n"
	.string "LEADER: ROXANNE$"

PetalburgCity_Text_CitySign:
	.string "PETALBURG CITY\n"
	.string "“A town you skip and then come back\l"
	.string "to later.”$"

PetalburgCity_Text_WallyHouseSign:
	.string "WALLY's VACATION HOUSE$"

PetalburgCity_Text_AreYouATrainer:
	.string "Excuse me!\p"
	.string "Let me guess, from the way you're\n"
	.string "dressed, are you a POKéMON TRAINER?$"

PetalburgCity_Text_WellMaybeNot:
	.string "… … … … … …\p"
	.string "Well, maybe not.\n"
	.string "Your clothes aren't all that dirty.\p"
	.string "You're either a rookie TRAINER,\n"
	.string "or maybe you're just an ordinary kid.$"

PetalburgCity_Text_ImLookingForTalentedTrainers:
	.string "I'm roaming the land in search of\n"
	.string "talented TRAINERS.\p"
	.string "I'm sorry to have taken your time.$"

@ ---------------------------------------------------------------------------------------------------------------
@ PETALBURG_05 rework 2 (Scenes 58, lore 2026-12-11): the RESEARCH AIDE (moved out of the GYM) blocks the west exit
@ at 3,10, west of the path to WALLY's house, so the whole town is open before him. Stepping onto 3,11-3,13
@ (VAR_PETALBURG_CITY_STATE 0) pushes the player back one step, like VINNY's gate, until WALLY is beaten AND the
@ GYM's DEVON CORP employee has been heard. Then that step (or talking to him) gives the treasure ZIGZAGOON, state 3
@ turns the triggers off. He then walks off east (Scenes 60 (7)), so he's never seen from ROUTE 104 and the old
@ "8+ tiles from the edge" rule doesn't matter.
@ Playtest 2026-12-12 (Scenes 60 (3)): he walks down to the player first (the triggers are straight below him), and
@ after line 1 and the push-back he walks back to his post.
PetalburgCity_EventScript_WestExitGate::
	lockall
	turnobject LOCALID_PLAYER, DIR_NORTH
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 12, PetalburgCity_EventScript_AideWalkDown1
	call_if_eq VAR_0x8005, 13, PetalburgCity_EventScript_AideWalkDown2
	call PetalburgCity_EventScript_CheckWestExitOpen
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_EventScript_AideGivesZigzagoon
	msgbox PetalburgCity_Text_AideHoldOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerPushedBack
	waitmovement 0
	call_if_eq VAR_0x8005, 12, PetalburgCity_EventScript_AideWalkBack1
	call_if_eq VAR_0x8005, 13, PetalburgCity_EventScript_AideWalkBack2
	releaseall
	end

PetalburgCity_EventScript_AideWalkDown1::
	applymovement LOCALID_PETALBURG_WEST_GATE, Common_Movement_WalkDown
	waitmovement 0
	return

PetalburgCity_EventScript_AideWalkDown2::
	applymovement LOCALID_PETALBURG_WEST_GATE, PetalburgCity_Movement_AideWalkDown2
	waitmovement 0
	return

PetalburgCity_EventScript_AideWalkBack1::
	applymovement LOCALID_PETALBURG_WEST_GATE, PetalburgCity_Movement_AideWalkBack1
	waitmovement 0
	return

PetalburgCity_EventScript_AideWalkBack2::
	applymovement LOCALID_PETALBURG_WEST_GATE, PetalburgCity_Movement_AideWalkBack2
	waitmovement 0
	return

PetalburgCity_Movement_AideWalkDown2:
	walk_down
	walk_down
	step_end

PetalburgCity_Movement_AideWalkBack1:
	walk_up
	face_down
	step_end

PetalburgCity_Movement_AideWalkBack2:
	walk_up
	walk_up
	face_down
	step_end

PetalburgCity_Movement_PlayerPushedBack:
	delay_8
	walk_right
	step_end

@ VAR_RESULT = TRUE once WALLY is beaten and the DEVON CORP employee in the GYM has been heard.
PetalburgCity_EventScript_CheckWestExitOpen::
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_HEARD_ROXANNE_IN_RUSTBORO, Common_EventScript_NopReturn
	goto_if_unset FLAG_DEFEATED_WALLY_PETALBURG, Common_EventScript_NopReturn
	setvar VAR_RESULT, TRUE
	return

PetalburgCity_EventScript_WestExitBlocker::
	lock
	faceplayer
	call PetalburgCity_EventScript_CheckWestExitOpen
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_EventScript_AideGivesZigzagoon
	msgbox PetalburgCity_Text_AideHoldOn, MSGBOX_DEFAULT
	release
	end

@ Treasure ZIGZAGOON (Core #42 / #66, moved here from the GYM): lvl 5, can't battle or gain EXP, digs things up
@ as you walk. GiveTreasureZigzagoon puts it straight into the COMPANION slot (reported as "to the party").
PetalburgCity_EventScript_AideGivesZigzagoon::
	msgbox PetalburgCity_Text_AideMetWally, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ZIGZAGOON
	special GiveTreasureZigzagoon
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, PetalburgCity_EventScript_ZigzagoonToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, PetalburgCity_EventScript_ZigzagoonToPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

PetalburgCity_EventScript_ZigzagoonToParty::
	call PetalburgCity_EventScript_ZigzagoonFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_AideExplainsZigzagoon
	fadescreen FADE_TO_BLACK
	special Companion_Nickname
	goto PetalburgCity_EventScript_AideExplainsZigzagoon
	end

PetalburgCity_EventScript_ZigzagoonToPC::
	call PetalburgCity_EventScript_ZigzagoonFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_ZigzagoonTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto PetalburgCity_EventScript_ZigzagoonTransferredToPC
	end

PetalburgCity_EventScript_ZigzagoonTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto PetalburgCity_EventScript_AideExplainsZigzagoon
	end

PetalburgCity_EventScript_ZigzagoonFanfare::
	@ The nickname prompt (gText_NicknameThisPokemon) reads STR_VAR_1: without this it showed whatever was left
	@ in it (playtest 2026-12-03: "300" with a full party).
	bufferspeciesname STR_VAR_1, SPECIES_ZIGZAGOON
	bufferspeciesname STR_VAR_2, SPECIES_ZIGZAGOON
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Text_ReceivedZigzagoon
	waitmessage
	waitfanfare
	return

@ Scenes 60 (7): after the gift he walks off east toward OLDALE, off screen, and is gone for good (his object is
@ hidden by FLAG_RECEIVED_TREASURE_ZIGZAGOON). He leaves along his own row; if the player stands right of him (talked
@ from 4,10) he steps down first.
PetalburgCity_EventScript_AideExplainsZigzagoon::
	setflag FLAG_RECEIVED_TREASURE_ZIGZAGOON
	setvar VAR_PETALBURG_CITY_STATE, 3 @ west exit triggers off
	msgbox PetalburgCity_Text_AideExplainsZigzagoon, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 4, PetalburgCity_EventScript_AideLeaveEast
	goto_if_ne VAR_0x8005, 10, PetalburgCity_EventScript_AideLeaveEast
	applymovement LOCALID_PETALBURG_WEST_GATE, Common_Movement_WalkDown
	waitmovement 0
PetalburgCity_EventScript_AideLeaveEast::
	applymovement LOCALID_PETALBURG_WEST_GATE, PetalburgCity_Movement_AideLeaveEast
	waitmovement 0
	removeobject LOCALID_PETALBURG_WEST_GATE
	releaseall
	end

PetalburgCity_Movement_AideLeaveEast:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ PETALBURG_02: JESUS (by the lake, 23,9) tells the hidden path through the water to the MAX REVIVE on the far shore.
@ Path tiles (walkable water metatiles 0x290-0x292, no encounters): 21,8 21,7 22,7 22,6 22,5 22,4 22,3 21,3,
@ then the grass at 21,2; the MAX REVIVE is at 19,2.
PetalburgCity_EventScript_LakeJesus::
	msgbox PetalburgCity_Text_LakeJesus, MSGBOX_NPC
	end

@ PETALBURG_03: red-eyed RATTATA by the POKéMON CENTER. Normal red-eyed wild battle (can't be caught, CAMERA works).
@ The first shot graded Photographed or better sets FLAG_PHOTOGRAPHED_PETALBURG_RATTATA (src/photography.c). It's
@ hidden (FLAG_HIDE_PETALBURG_RED_EYED_RATTATA) only after a battle the player WINS, once that photo exists.
PetalburgCity_EventScript_RedEyedRattata::
	lock
	faceplayer
	playmoncry SPECIES_RATTATA, CRY_MODE_NORMAL
	waitmoncry
	@ Playtest 2026-12-03: lvl 8 (round 2: was 9), knows HYPER FANG on top of its default moves.
	setwildbattle SPECIES_RATTATA, 8
	callnative RedEyed_SetWildLeadRedEyed
	setvar VAR_0x8004, MOVE_HYPER_FANG
	setvar VAR_0x8005, FALSE
	callnative RedEyed_SetWildLeadMove
	dowildbattle
	@ Core #54: the battle can't be escaped, so the script only gets here after a WIN (a whiteout warps away and
	@ the RATTATA stays; a photo taken in that battle still counts). NOTEBOOK clue (row 3710) after the first win.
	@ It leaves after a win once its photo exists (this battle or an earlier one); without one it stays to retry.
	@ Playtest 2026-12-12 (Scenes 60): the sprite goes first, then the NOTEBOOK note, then BIRCH's call.
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, PetalburgCity_EventScript_RedEyedRattataStays
	goto_if_unset FLAG_PHOTOGRAPHED_PETALBURG_RATTATA, PetalburgCity_EventScript_RedEyedRattataNoPhoto
	setflag FLAG_HIDE_PETALBURG_RED_EYED_RATTATA
	removeobject LOCALID_PETALBURG_RED_EYED_RATTATA
	call PetalburgCity_EventScript_RattataClue
	call EventScript_BirchRattataPhotoCall
	release
	end

PetalburgCity_EventScript_RedEyedRattataNoPhoto::
	call PetalburgCity_EventScript_RattataClue
PetalburgCity_EventScript_RedEyedRattataStays::
	release
	end

PetalburgCity_EventScript_RattataClue::
	goto_if_set FLAG_CLUE_PETALBURG_RATTATA, Common_EventScript_NopReturn
	delay 30
	msgbox gText_AddedNoteToNotebook, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_CLUE_PETALBURG_RATTATA
	return

@ PETALBURG_04: SCOTT stays until he gives the EXP. SHARE (Core #44), for 5 different species photographed.
PetalburgCity_EventScript_ScottTalk::
	lock
	faceplayer
	specialvar VAR_RESULT, GetPhotographedSpeciesCountSpecial
	goto_if_ge VAR_RESULT, 5, PetalburgCity_EventScript_ScottGiveExpShare
	buffernumberstring STR_VAR_1, VAR_RESULT @ Story dialogue 3693: species photographed so far
	msgbox PetalburgCity_Text_ScottAskForPhotos, MSGBOX_DEFAULT
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	release
	end

PetalburgCity_EventScript_ScottGiveExpShare::
	call_if_eq VAR_SCOTT_PETALBURG_ENCOUNTER, 0, PetalburgCity_EventScript_ScottIntro
	msgbox PetalburgCity_Text_ScottFiveAlready, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EXP_SHARE
	setvar VAR_EXP_SHARE_MODE, EXP_SHARE_MODE_PARTY @ Core #44: starts in PARTY mode
	msgbox PetalburgCity_Text_ScottExplainExpShare, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	setvar VAR_SCOTT_STATE, 1
	@ Leaves west like vanilla. If the player is on his left (facing east), he steps down first to go around.
	call_if_eq VAR_FACING, DIR_EAST, PetalburgCity_EventScript_ScottStepAround
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottLeaveWest
	waitmovement 0
	removeobject LOCALID_PETALBURG_SCOTT
	release
	end

PetalburgCity_EventScript_ScottIntro::
	msgbox PetalburgCity_Text_ScottIntro, MSGBOX_DEFAULT
	return

PetalburgCity_EventScript_ScottStepAround::
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkDown
	waitmovement 0
	return

PetalburgCity_Movement_ScottLeaveWest:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Story dialogue 3696.
PetalburgCity_Text_AideHoldOn:
	.string "RESEARCH AIDE: Hold on! Before you\n"
	.string "head for the WOODS, check in at\l"
	.string "the GYM.\p"
	.string "And watch out for the boy visiting\n"
	.string "his mom on this side of town.$"

@ Story dialogue 3678.
PetalburgCity_Text_AideMetWally:
	.string "RESEARCH AIDE: Oh, you met WALLY?\p"
	.string "I tried to give him this ZIGZAGOON,\n"
	.string "but he didn't want it because it\l"
	.string "doesn't battle.\p"
	.string "I think it likes you better anyway.$"

PetalburgCity_Text_ReceivedZigzagoon:
	.string "{PLAYER} received ZIGZAGOON!$"

PetalburgCity_Text_AideExplainsZigzagoon:
	.string "It won't battle, but it has a great\n"
	.string "nose, and it'll follow you\l"
	.string "everywhere.\p"
	.string "Every so often as you walk, it digs\n"
	.string "something up.\p"
	.string "Sometimes it's an item that powers up\n"
	.string "a certain type of move, depending on\l"
	.string "where you are and the weather.\p"
	.string "Other aides out there can help train\n"
	.string "its nose, for a price.$"

PetalburgCity_Text_LakeJesus:
	.string "JESUS: Oh, the water? Walking on it\n"
	.string "is easier than it looks.\p"
	.string "You just have to have a little\n"
	.string "faith.$"

PetalburgCity_Text_StormingOnRoute104:
	.string "It's been storming like crazy on\n"
	.string "ROUTE 104 lately.\p"
	.string "Some folks think the weather is what's\n"
	.string "making POKéMON glow red.\p"
	.string "Me? I just think HOENN's gotten weird.$"

PetalburgCity_Text_ScottIntro:
	.string "SCOTT: Hi! I'm SCOTT.\n"
	.string "I travel around looking for TRAINERS\l"
	.string "with real talent.$"

PetalburgCity_Text_ScottAskForPhotos:
	.string "SCOTT: Hi! I'm SCOTT.\n"
	.string "I travel around looking for TRAINERS\l"
	.string "with real talent.\p"
	.string "Is that a CAMERA? I've heard about\n"
	.string "those.\p"
	.string "Tell you what. Photograph 5 different\n"
	.string "kinds of POKéMON and come show me.\p"
	.string "You've photographed {STR_VAR_1} so far.\p"
	.string "I'll make it worth your while!$"

PetalburgCity_Text_ScottFiveAlready:
	.string "SCOTT: Wow, you've photographed\n"
	.string "5 POKéMON already!\p"
	.string "Nice shooting, {PLAYER}.\n"
	.string "Here, take this.$"

PetalburgCity_Text_ScottExplainExpShare:
	.string "SCOTT: Use it from your BAG to share\n"
	.string "EXP with your whole team, or pick\l"
	.string "one POKéMON to train up.\p"
	.string "Keep it up. I'll be watching!$"
