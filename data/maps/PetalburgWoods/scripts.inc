@ BestRomHackEver: PETALBURG WOODS after CELEBI was taken (Scenes PETALBURG_WOODS_02 to _07, Chase 2026-12-03/04).
@ - Sick forest (_03): perpetual dusk, wild POKéMON at 80% HP and confused (src/petalburg_woods.c,
@   include/config/petalburg_woods.h), grey trees and grass (the WOODS' own tileset, gTileset_PetalburgWoods), and a
@   one-time "frozen in evening light" text on the first entry.
@ - SLAKOTH statue (33,33) next to the first ledge gap (32,32) (_04 step 1). Until a SLAKOTH is offered, stepping
@   into the clearing past the gap (x36 rows 22-25, or x42-45 row 22 from the second gap at 43,20) warps the player
@   back in front of the statue. VAR_TEMP_D = 1 turns those triggers off (set on entry once the flag is set).
@ - Tree of life in the NE corner (x42-44 rows 0-3, FORTREE's big tree, ashen leaves), the CELEBI statue (45,4; rubble
@   until the puzzle is solved) and the red-eyed BRELOOM (43,4) on the single-tile path to them (_04 steps 2-3).
@   Standing at 44,4 the player faces north for the tree and east for the statue. The puzzle's EGG appears at 42,4,
@   in front of the tree (a map tile, like the rubble), until it's taken.
@ - Left track (_05 step 0): fallen log (26,23 / 27,23) and the LOG WORKER, until the BRELOOM is photographed and
@   beaten. Headbutt tree (Core #56) at x24-25 rows 20-21, between the two fallen logs.
@ - ROUTE 104 North exit (_05 steps 1-2): 2nd fallen tree (14,6 / 15,6), the DEVON WORKER pinned against it (15,7)
@   and the TEAM MAGMA GRUNT (15,8). Then MEWTWO (17,6) watches from the trees.
PetalburgWoods_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PetalburgWoods_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgWoods_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgWoods_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PetalburgWoods_OnWarp
	.byte 0

@ The loop warp lands the player on (33,34), under the SLAKOTH statue. The warp resets the player's facing, so they're
@ turned to face the statue here, after the map has loaded and before the screen fades in (no visible turn). Only
@ while the loop is on (VAR_TEMP_D 0).
PetalburgWoods_OnWarp:
	map_script_2 VAR_TEMP_D, 0, PetalburgWoods_EventScript_TryFaceSlakothStatue
	.2byte 0

PetalburgWoods_EventScript_TryFaceSlakothStatue::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_ne VAR_TEMP_0, 33, PetalburgWoods_EventScript_TryFaceSlakothStatueEnd
	goto_if_ne VAR_TEMP_1, 34, PetalburgWoods_EventScript_TryFaceSlakothStatueEnd
	turnobject LOCALID_PLAYER, DIR_NORTH
PetalburgWoods_EventScript_TryFaceSlakothStatueEnd::
	end

PetalburgWoods_OnLoad:
	call_if_unset FLAG_CELEBI_STATUE_RESTORED, PetalburgWoods_EventScript_PlaceCelebiRubble
	call_if_set FLAG_CELEBI_STATUE_RESTORED, PetalburgWoods_EventScript_TryPlaceCelebiEgg
	call_if_unset FLAG_HIDE_PETALBURG_WOODS_BRELOOM, PetalburgWoods_EventScript_PlaceFallenLog
	call_if_unset FLAG_PETALBURG_WOODS_NORTH_LOG_CLEARED, PetalburgWoods_EventScript_PlaceNorthLog
	end

@ Until the puzzle is solved the CELEBI statue is a pile of rubble (a map tile at 45,4 with a sign event that runs
@ the statue script); the whole statue object is hidden by FLAG_TEMP_14 (set on entry).
PetalburgWoods_EventScript_PlaceCelebiRubble::
	setmetatile 45, 4, METATILE_PetalburgWoods_CelebiRubble, TRUE
	return

@ After the puzzle, until it's taken: the EGG in front of the tree of life (a solid map tile at 42,4 with a sign event).
PetalburgWoods_EventScript_TryPlaceCelebiEgg::
	goto_if_set FLAG_RECEIVED_CELEBI_EGG, Common_EventScript_NopReturn
	setmetatile 42, 4, METATILE_PetalburgWoods_CelebiEgg, TRUE
	return

PetalburgWoods_EventScript_HideCelebiStatue::
	setflag FLAG_TEMP_14
	return

PetalburgWoods_EventScript_PlaceFallenLog::
	setmetatile 26, 23, METATILE_PetalburgWoods_FallenLog_Left, TRUE
	setmetatile 27, 23, METATILE_PetalburgWoods_FallenLog_Right, TRUE
	return

@ Not when the player arrives from ROUTE 104 North (rows 5 and up), so nobody gets stuck between the warp and the log.
PetalburgWoods_EventScript_PlaceNorthLog::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_lt VAR_TEMP_1, 6, Common_EventScript_NopReturn
	setmetatile 14, 6, METATILE_PetalburgWoods_FallenLog_Left, TRUE
	setmetatile 15, 6, METATILE_PetalburgWoods_FallenLog_Right, TRUE
	return

PetalburgWoods_OnTransition:
	setflag FLAG_HIDE_PETALBURG_WOODS_MEWTWO
	call_if_set FLAG_PETALBURG_WOODS_SLAKOTH_GIVEN, PetalburgWoods_EventScript_StopLostLoop
	call_if_set FLAG_PETALBURG_WOODS_LYLE_APPROACHED, PetalburgWoods_EventScript_StopLyle
	call_if_set FLAG_HIDE_PETALBURG_WOODS_BRELOOM, PetalburgWoods_EventScript_MoveLogWorkerAside
	call_if_set FLAG_PETALBURG_WOODS_NORTH_LOG_CLEARED, PetalburgWoods_EventScript_MoveLogWorkerNorth
	call_if_unset FLAG_SEEN_WOODS_FROZEN_TIME_TEXT, PetalburgWoods_EventScript_QueueFrozenTimeText
	call_if_unset FLAG_CELEBI_STATUE_RESTORED, PetalburgWoods_EventScript_HideCelebiStatue
	end

PetalburgWoods_EventScript_StopLostLoop::
	setvar VAR_TEMP_D, 1
	return

PetalburgWoods_EventScript_StopLyle::
	setvar VAR_TEMP_C, 1
	return

PetalburgWoods_EventScript_MoveLogWorkerAside::
	setobjectxyperm LOCALID_PETALBURG_WOODS_LOG_WORKER, 25, 24
	setobjectmovementtype LOCALID_PETALBURG_WOODS_LOG_WORKER, MOVEMENT_TYPE_FACE_DOWN
	return

PetalburgWoods_EventScript_MoveLogWorkerNorth::
	setobjectxyperm LOCALID_PETALBURG_WOODS_LOG_WORKER, 13, 6
	setobjectmovementtype LOCALID_PETALBURG_WOODS_LOG_WORKER, MOVEMENT_TYPE_FACE_DOWN
	return

PetalburgWoods_EventScript_QueueFrozenTimeText::
	setvar VAR_TEMP_E, 1
	return

PetalburgWoods_OnFrame:
	map_script_2 VAR_TEMP_E, 1, PetalburgWoods_EventScript_FrozenTimeText
	.2byte 0

@ PETALBURG_WOODS_03: first entry only, from either entrance (story dialogue PetalburgWoods_EnterText).
PetalburgWoods_EventScript_FrozenTimeText::
	lockall
	msgbox PetalburgWoods_Text_FrozenInEveningLight, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SEEN_WOODS_FROZEN_TIME_TEXT
	setvar VAR_TEMP_E, 0
	releaseall
	end

@ PETALBURG_WOODS_04 step 1: the forest turns the player around (short fade, back in front of the SLAKOTH statue).
@ The player keeps the direction they walked in with; PetalburgWoods_OnWarp turns them to the statue while the screen
@ is still black.
PetalburgWoods_EventScript_LostLoop::
	lockall
	warpsilent MAP_PETALBURG_WOODS, 33, 34
	waitstate
	releaseall
	end

PetalburgWoods_EventScript_SlakothStatue::
	lockall
	goto_if_set FLAG_PETALBURG_WOODS_SLAKOTH_GIVEN, PetalburgWoods_EventScript_SlakothStatueContent
	msgbox PetalburgWoods_Text_SlakothStatue, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgWoods_EventScript_SlakothStatueEnd
	setvar VAR_0x8004, SPECIES_SLAKOTH
	callnative PetalburgWoods_CountPartySpecies
	goto_if_eq VAR_RESULT, 0, PetalburgWoods_EventScript_SlakothStatueNotNeeded
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, PetalburgWoods_EventScript_SlakothStatueEnd
	setvar VAR_0x8005, SPECIES_SLAKOTH
	callnative PetalburgWoods_CheckDonation
	goto_if_eq VAR_RESULT, 1, PetalburgWoods_EventScript_SlakothStatueNotNeeded
	goto_if_eq VAR_RESULT, 2, PetalburgWoods_EventScript_SlakothStatueLastMon
	callnative PetalburgWoods_RemoveChosenMon
	setflag FLAG_PETALBURG_WOODS_SLAKOTH_GIVEN
	setvar VAR_TEMP_D, 1
	msgbox PetalburgWoods_Text_LeftSlakoth, MSGBOX_DEFAULT
	releaseall
	end

PetalburgWoods_EventScript_SlakothStatueNotNeeded::
	msgbox PetalburgWoods_Text_NotWhatTheForestNeeds, MSGBOX_DEFAULT
	releaseall
	end

PetalburgWoods_EventScript_SlakothStatueLastMon::
	msgbox PetalburgWoods_Text_CantLeaveLastMon, MSGBOX_DEFAULT
	releaseall
	end

PetalburgWoods_EventScript_SlakothStatueContent::
	msgbox PetalburgWoods_Text_SlakothStatueContent, MSGBOX_DEFAULT
PetalburgWoods_EventScript_SlakothStatueEnd::
	releaseall
	end

@ PETALBURG_WOODS_04 step 3 (Scenes row 42): the sliding-tile puzzle (src/celebi_puzzle.c). B leaves it and keeps the
@ board; then the statue offers CONTINUE / START OVER / CANCEL. Solving it sets FLAG_CELEBI_STATUE_RESTORED, which
@ stops the WOODS wild POKéMON starting confused and at 80% HP (src/petalburg_woods.c).
PetalburgWoods_EventScript_CelebiStatue::
	lockall
	goto_if_set FLAG_CELEBI_STATUE_RESTORED, PetalburgWoods_EventScript_CelebiStatueRestored
	goto_if_set FLAG_CELEBI_PUZZLE_STARTED, PetalburgWoods_EventScript_CelebiStatueInProgress
	msgbox PetalburgWoods_Text_CelebiStatue, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgWoods_EventScript_CelebiStatueEnd
	setvar VAR_0x8004, 1
	goto PetalburgWoods_EventScript_CelebiPuzzle

PetalburgWoods_EventScript_CelebiStatueInProgress::
	message PetalburgWoods_Text_CelebiStatueSmashed
	waitmessage
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PetalburgWoods_Text_PuzzleContinue, PetalburgWoods_Text_PuzzleStartOver, PetalburgWoods_Text_PuzzleCancel
	closemessage
	goto_if_eq VAR_RESULT, 0, PetalburgWoods_EventScript_CelebiPuzzleContinue
	goto_if_eq VAR_RESULT, 1, PetalburgWoods_EventScript_CelebiPuzzleStartOver
	goto PetalburgWoods_EventScript_CelebiStatueEnd

PetalburgWoods_EventScript_CelebiPuzzleContinue::
	setvar VAR_0x8004, 0
	goto PetalburgWoods_EventScript_CelebiPuzzle
PetalburgWoods_EventScript_CelebiPuzzleStartOver::
	setvar VAR_0x8004, 1
PetalburgWoods_EventScript_CelebiPuzzle::
	closemessage
	fadescreen FADE_TO_BLACK
	special CelebiPuzzle_Start
	waitstate
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_CelebiStatueEnd
	setflag FLAG_CELEBI_STATUE_RESTORED
	@ The rubble becomes the whole statue, and the EGG appears in front of the tree of life.
	setmetatile 45, 4, METATILE_General_Grass, FALSE
	setmetatile 42, 4, METATILE_PetalburgWoods_CelebiEgg, TRUE
	special DrawWholeMapView
	clearflag FLAG_TEMP_14
	addobject LOCALID_PETALBURG_WOODS_CELEBI_STATUE
	playfanfare MUS_LEVEL_UP
	msgbox PetalburgWoods_Text_CelebiStatueSolved, MSGBOX_DEFAULT
	waitfanfare
	msgbox PetalburgWoods_Text_EggAppeared, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ Story dialogue 3756: the reward, an EGG that hatches into EXEGGCUTE, picked up from in front of the tree of life.
@ With a full party it stays there (FLAG_RECEIVED_CELEBI_EGG is set only when it's taken). Nothing happens before the
@ puzzle is solved or after the EGG is taken.
PetalburgWoods_EventScript_CelebiEgg::
	goto_if_unset FLAG_CELEBI_STATUE_RESTORED, PetalburgWoods_EventScript_CelebiEggNone
	goto_if_set FLAG_RECEIVED_CELEBI_EGG, PetalburgWoods_EventScript_CelebiEggNone
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgWoods_EventScript_CelebiEggNoRoom
	setflag FLAG_RECEIVED_CELEBI_EGG
	setmetatile 42, 4, METATILE_General_Grass, FALSE
	special DrawWholeMapView
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgWoods_Text_ReceivedEgg
	waitfanfare
	giveegg SPECIES_EXEGGCUTE
	closemessage
	releaseall
	end

PetalburgWoods_EventScript_CelebiEggNoRoom::
	msgbox PetalburgWoods_Text_NoRoomForEgg, MSGBOX_DEFAULT
	closemessage
	releaseall
PetalburgWoods_EventScript_CelebiEggNone::
	end

PetalburgWoods_EventScript_CelebiStatueRestored::
	msgbox PetalburgWoods_Text_CelebiStatueRestored, MSGBOX_DEFAULT
PetalburgWoods_EventScript_CelebiStatueEnd::
	closemessage
	releaseall
	end

PetalburgWoods_EventScript_TreeOfLife::
	msgbox PetalburgWoods_Text_TreeOfLife, MSGBOX_SIGN
	end

@ PETALBURG_WOODS_04 step 2: red-eyed BRELOOM guarding the tree of life. Same pattern as the PETALBURG RATTATA:
@ the first shot graded Photographed or better sets FLAG_PHOTOGRAPHED_PETALBURG_WOODS_BRELOOM (src/photography.c),
@ and it's hidden only after a battle the player WINS once that photo exists. That also clears the left-track log,
@ then the NOTEBOOK clue TREE OF LIFE, then BIRCH's BRELOOM call (playtest 2026-12-12: sprite, note, call).
PetalburgWoods_EventScript_RedEyedBreloom::
	lock
	faceplayer
	playmoncry SPECIES_BRELOOM, CRY_MODE_NORMAL
	waitmoncry
	setwildbattle SPECIES_BRELOOM, 11
	callnative RedEyed_SetWildLeadRedEyed
	setvar VAR_0x8004, MOVE_TACKLE
	setvar VAR_0x8005, MOVE_ABSORB
	setvar VAR_0x8006, MOVE_STUN_SPORE
	setvar VAR_0x8007, MOVE_LEECH_SEED
	callnative RedEyed_SetWildLeadMoves
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, PetalburgWoods_EventScript_RedEyedBreloomStays
	goto_if_unset FLAG_PHOTOGRAPHED_PETALBURG_WOODS_BRELOOM, PetalburgWoods_EventScript_RedEyedBreloomStays
	setflag FLAG_HIDE_PETALBURG_WOODS_BRELOOM
	removeobject LOCALID_PETALBURG_WOODS_BRELOOM
	call PetalburgWoods_EventScript_ClearFallenLog
	goto_if_set FLAG_CLUE_TREE_OF_LIFE, PetalburgWoods_EventScript_RedEyedBreloomClueDone
	delay 30
	msgbox gText_AddedNoteToNotebook, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_CLUE_TREE_OF_LIFE
PetalburgWoods_EventScript_RedEyedBreloomClueDone::
	call PetalburgWoods_EventScript_BirchBreloomCall
PetalburgWoods_EventScript_RedEyedBreloomStays::
	release
	end

@ Story dialogue 3729: quest photo 2 of 3 (lore 2026-12-11: BIRCH's calls are tied to each quest photo, not a count).
PetalburgWoods_EventScript_BirchBreloomCall::
	delay 30
	pokenavcall PetalburgWoods_Text_BirchBreloomCall
	waitmessage
	closemessage
	return

PetalburgWoods_EventScript_ClearFallenLog::
	setmetatile 26, 23, METATILE_General_Grass, FALSE
	setmetatile 27, 23, METATILE_General_Grass, FALSE
	special DrawWholeMapView
	setobjectxyperm LOCALID_PETALBURG_WOODS_LOG_WORKER, 25, 24
	setobjectxy LOCALID_PETALBURG_WOODS_LOG_WORKER, 25, 24
	setobjectmovementtype LOCALID_PETALBURG_WOODS_LOG_WORKER, MOVEMENT_TYPE_FACE_DOWN
	return

PetalburgWoods_EventScript_LogWorker::
	goto_if_set FLAG_PETALBURG_WOODS_MEWTWO_SEEN, PetalburgWoods_EventScript_LogWorkerAfterMewtwo
	goto_if_set FLAG_HIDE_PETALBURG_WOODS_BRELOOM, PetalburgWoods_EventScript_LogWorkerCleared
	msgbox PetalburgWoods_Text_LogWorkerBlocked, MSGBOX_NPC
	end

PetalburgWoods_EventScript_LogWorkerCleared::
	msgbox PetalburgWoods_Text_LogWorkerCleared, MSGBOX_NPC
	end

PetalburgWoods_EventScript_LogWorkerAfterMewtwo::
	msgbox PetalburgWoods_Text_LogWorkerAfterMewtwo, MSGBOX_NPC
	end

@ PETALBURG_WOODS_05 step 1 (replaces the vanilla AQUA grunt scene, now at the ROUTE 104 North exit).
@ Kept from vanilla: VAR_PETALBURG_WOODS_STATE 0 -> 1 (also gates these triggers), the two objects and their hide
@ flags (set by removeobject) and TRAINER_GRUNT_PETALBURG_WOODS. Nothing outside this map reads them.
@ Each trigger tile first walks the player to 15,9, right below the GRUNT, so the rest of the scene is fixed.
PetalburgWoods_EventScript_MagmaSceneRow9_12::
	setvar VAR_0x8008, 12
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneRow9_13::
	setvar VAR_0x8008, 13
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneRow9_14::
	setvar VAR_0x8008, 14
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneRow9_15::
	setvar VAR_0x8008, 15
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneRow9_16::
	setvar VAR_0x8008, 16
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneRow9_17::
	setvar VAR_0x8008, 17
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneCol13_6::
	setvar VAR_0x8008, 6
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneCol13_7::
	setvar VAR_0x8008, 7
	goto PetalburgWoods_EventScript_MagmaSceneStart
PetalburgWoods_EventScript_MagmaSceneCol13_8::
	setvar VAR_0x8008, 8
	goto PetalburgWoods_EventScript_MagmaSceneStart

PetalburgWoods_EventScript_MagmaSceneStart::
	lockall
	@ Only after the left-track log is gone (the plaza can't be reached before that without CUT).
	goto_if_unset FLAG_HIDE_PETALBURG_WOODS_BRELOOM, PetalburgWoods_EventScript_MagmaSceneNotYet
	@ The DEVON WORKER is carrying CELEBI (in the prototype DEVON BALL), so the POKéDEX quietly registers it as seen.
	callnative PetalburgWoods_SetCelebiSeen
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox PetalburgWoods_Text_GruntHandItOver, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 12, PetalburgWoods_EventScript_PlayerFrom12
	call_if_eq VAR_0x8008, 13, PetalburgWoods_EventScript_PlayerFrom13
	call_if_eq VAR_0x8008, 14, PetalburgWoods_EventScript_PlayerFrom14
	call_if_eq VAR_0x8008, 16, PetalburgWoods_EventScript_PlayerFrom16
	call_if_eq VAR_0x8008, 17, PetalburgWoods_EventScript_PlayerFrom17
	call_if_eq VAR_0x8008, 6, PetalburgWoods_EventScript_PlayerFromCol6
	call_if_eq VAR_0x8008, 7, PetalburgWoods_EventScript_PlayerFromCol7
	call_if_eq VAR_0x8008, 8, PetalburgWoods_EventScript_PlayerFromCol8
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox PetalburgWoods_Text_GruntAKid, MSGBOX_DEFAULT
	closemessage
	@ Losing: normal whiteout; the pair stays and the scene plays again (VAR_PETALBURG_WOODS_STATE is still 0).
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_GruntDefeat
	msgbox PetalburgWoods_Text_GruntRunsOff, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_GruntFlee
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchGruntFlee
	@ Wait for the GRUNT's own run (waitmovement 0 only waits for the last object moved, the player's short turn).
	waitmovement LOCALID_PETALBURG_WOODS_GRUNT
	removeobject LOCALID_PETALBURG_WOODS_GRUNT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ Story dialogue 3769: NOTEBOOK clue, before the DEVON WORKER talks.
	msgbox gText_AddedNoteToNotebook, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_CLUE_MAGMA_RED_GLOW
	@ The DEVON WORKER steps toward the player (15,7 -> 15,8) before his first line.
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkDown
	waitmovement 0
	msgbox PetalburgWoods_Text_DevonWorkerThanks, MSGBOX_DEFAULT
	closemessage
	@ The LOG WORKER walks up from the west and clears the 2nd fallen tree (fade).
	@ Despawn him wherever he is, then spawn him fresh at 7,9 (his object uses temp flag FLAG_TEMP_13, so he's
	@ back on every map load).
	removeobject LOCALID_PETALBURG_WOODS_LOG_WORKER
	setobjectxyperm LOCALID_PETALBURG_WOODS_LOG_WORKER, 7, 9
	setobjectmovementtype LOCALID_PETALBURG_WOODS_LOG_WORKER, MOVEMENT_TYPE_FACE_RIGHT
	clearflag FLAG_TEMP_13
	addobject LOCALID_PETALBURG_WOODS_LOG_WORKER
	applymovement LOCALID_PETALBURG_WOODS_LOG_WORKER, PetalburgWoods_Movement_LogWorkerArrives
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_LogWorkerAnotherOne, MSGBOX_DEFAULT
	closemessage
	@ fadescreenswapbuffers, not fadescreen: a plain fade on the same map re-applies the dusk tint (screen too dark).
	fadescreenswapbuffers FADE_TO_BLACK
	setmetatile 14, 6, METATILE_General_Grass, FALSE
	setmetatile 15, 6, METATILE_General_Grass, FALSE
	special DrawWholeMapView
	setflag FLAG_PETALBURG_WOODS_NORTH_LOG_CLEARED
	setobjectxyperm LOCALID_PETALBURG_WOODS_LOG_WORKER, 13, 6
	setobjectmovementtype LOCALID_PETALBURG_WOODS_LOG_WORKER, MOVEMENT_TYPE_FACE_DOWN
	playse SE_M_STRENGTH
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox PetalburgWoods_Text_LogWorkerWayIsClear, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_DevonWorkerLeaves, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonWorkerExit
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	goto PetalburgWoods_EventScript_MewtwoScene
	end

PetalburgWoods_EventScript_MagmaSceneNotYet::
	releaseall
	end

PetalburgWoods_EventScript_PlayerFrom12::
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_Right3
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFrom13::
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_Right2
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFrom14::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFrom16::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFrom17::
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_Left2
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFromCol6::
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_FromCol6
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFromCol7::
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_FromCol7
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFromCol8::
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_FromCol8
	waitmovement 0
	return

@ PETALBURG_WOODS_05 step 2: right after the DEVON WORKER has left. Plays once (it's the end of the one-time scene).
PetalburgWoods_EventScript_MewtwoScene::
	applymovement LOCALID_PETALBURG_WOODS_LOG_WORKER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WOODS_LOG_WORKER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PetalburgWoods_Text_LogWorkerSpotsMewtwo, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_PETALBURG_WOODS_MEWTWO
	addobject LOCALID_PETALBURG_WOODS_MEWTWO
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PETALBURG_WOODS_MEWTWO, PetalburgWoods_Movement_MewtwoApproaches
	waitmovement LOCALID_PETALBURG_WOODS_MEWTWO
	delay 30
	msgbox PetalburgWoods_Text_Mewtwo, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_PETALBURG_WOODS_MEWTWO
	fadescreenswapbuffers FADE_FROM_WHITE
	setflag FLAG_PETALBURG_WOODS_MEWTWO_SEEN
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_LogWorkerAfterMewtwo, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox gText_AddedNoteToNotebook, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_CLUE_WOODS_WATCHER
	@ Story dialogue 3772: the woodcutter registers in the POKeNAV as CHAINSAW GUY.
	msgbox PetalburgWoods_Text_LogWorkerRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PetalburgWoods_Text_RegisteredChainsawGuy, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_CHAINSAW_GUY_MATCH_CALL
	fadedefaultbgm
	releaseall
	end

PetalburgWoods_Text_LogWorkerRegister:
	.string "Here, take my number.\p"
	.string "If anything else happens to this\n"
	.string "forest, I'll give you a call.$"

PetalburgWoods_Text_RegisteredChainsawGuy:
	.string "Registered CHAINSAW GUY\n"
	.string "in the POKéNAV.$"

@ Talking to the pair (only possible before the scene can start, e.g. coming round with CUT before the BRELOOM).
PetalburgWoods_EventScript_MagmaGrunt::
PetalburgWoods_EventScript_DevonWorker::
	msgbox PetalburgWoods_Text_GruntHandItOver, MSGBOX_SIGN
	end

@ PETALBURG_WOODS_07 step 2: BUG CATCHER LYLE spots the player and walks up, but doesn't battle. Once only.
@ His vanilla trainer sight is replaced by trigger tiles on his 3 lines of sight (range 3), because the engine's
@ trainer approach always ends in a battle.
PetalburgWoods_EventScript_Lyle::
	msgbox PetalburgWoods_Text_LyleNoMood, MSGBOX_NPC
	setflag FLAG_PETALBURG_WOODS_LYLE_APPROACHED
	setvar VAR_TEMP_C, 1
	end

PetalburgWoods_EventScript_LyleSpotsDown1::
	lockall
	setvar VAR_0x8008, 0
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsDown1
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsDown2::
	lockall
	setvar VAR_0x8008, 0
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsDown2
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsDown3::
	lockall
	setvar VAR_0x8008, 0
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsDown3
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsLeft1::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsLeft1
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsLeft2::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsLeft2
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsLeft3::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsLeft3
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsRight1::
	lockall
	setvar VAR_0x8008, 2
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsRight1
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsRight2::
	lockall
	setvar VAR_0x8008, 2
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsRight2
	goto PetalburgWoods_EventScript_LyleApproaches
PetalburgWoods_EventScript_LyleSpotsRight3::
	lockall
	setvar VAR_0x8008, 2
	applymovement LOCALID_PETALBURG_WOODS_LYLE, PetalburgWoods_Movement_LyleSpotsRight3
	goto PetalburgWoods_EventScript_LyleApproaches

PetalburgWoods_EventScript_LyleApproaches::
	playse SE_PIN
	waitmovement 0
	call_if_eq VAR_0x8008, 0, PetalburgWoods_EventScript_PlayerFaceUp
	call_if_eq VAR_0x8008, 1, PetalburgWoods_EventScript_PlayerFaceRight
	call_if_eq VAR_0x8008, 2, PetalburgWoods_EventScript_PlayerFaceLeft
	msgbox PetalburgWoods_Text_LyleNoMood, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_PETALBURG_WOODS_LYLE_APPROACHED
	setvar VAR_TEMP_C, 1
	releaseall
	end

PetalburgWoods_EventScript_PlayerFaceUp::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFaceRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return
PetalburgWoods_EventScript_PlayerFaceLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PetalburgWoods_Movement_LyleSpotsDown1:
	face_down
	emote_exclamation_mark
	step_end
PetalburgWoods_Movement_LyleSpotsDown2:
	face_down
	emote_exclamation_mark
	walk_down
	step_end
PetalburgWoods_Movement_LyleSpotsDown3:
	face_down
	emote_exclamation_mark
	walk_down
	walk_down
	step_end
PetalburgWoods_Movement_LyleSpotsLeft1:
	face_left
	emote_exclamation_mark
	step_end
PetalburgWoods_Movement_LyleSpotsLeft2:
	face_left
	emote_exclamation_mark
	walk_left
	step_end
PetalburgWoods_Movement_LyleSpotsLeft3:
	face_left
	emote_exclamation_mark
	walk_left
	walk_left
	step_end
PetalburgWoods_Movement_LyleSpotsRight1:
	face_right
	emote_exclamation_mark
	step_end
PetalburgWoods_Movement_LyleSpotsRight2:
	face_right
	emote_exclamation_mark
	walk_right
	step_end
PetalburgWoods_Movement_LyleSpotsRight3:
	face_right
	emote_exclamation_mark
	walk_right
	walk_right
	step_end

PetalburgWoods_Movement_Right3:
	walk_right
PetalburgWoods_Movement_Right2:
	walk_right
	walk_right
	step_end

PetalburgWoods_Movement_Left2:
	walk_left
	walk_left
	step_end

PetalburgWoods_Movement_FromCol6:
	walk_down
PetalburgWoods_Movement_FromCol7:
	walk_down
PetalburgWoods_Movement_FromCol8:
	walk_down
	walk_right
	walk_right
	step_end

@ GRUNT at 15,8 runs off south down the plaza, jumps the ledge at row 14 and keeps going (hidden after).
PetalburgWoods_Movement_GruntFlee:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	jump_2_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_WatchGruntFlee:
	delay_8
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_down
	step_end

@ From 7,9 (just off screen) along row 9 and up column 12 to 13,6, beside the 2nd fallen tree.
PetalburgWoods_Movement_LogWorkerArrives:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_right
	face_right
	step_end

@ MEWTWO starts hidden in the trees east of the plaza (19,9) and walks left to stand next to the player (16,9).
PetalburgWoods_Movement_MewtwoApproaches:
	delay_16
	walk_slow_left
	walk_slow_left
	walk_slow_left
	delay_8
	step_end

@ DEVON WORKER at 15,8 leaves north through the cleared exit.
PetalburgWoods_Movement_DevonWorkerExit:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

@ PETALBURG_WOODS_07 step 3 (row 3740): the rare POKéMON he's found.
PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_RarePokemon, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

@ PETALBURG_WOODS_07 (row 3732): no MIRACLE SEED any more; she heard the CELEBI statue shatter.
PetalburgWoods_EventScript_Girl::
	msgbox PetalburgWoods_Text_StatueShattered, MSGBOX_NPC
	end

@ PETALBURG_WOODS_07 (row 3735): the first sign from ROUTE 104 South.
PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_SurveyPermit, MSGBOX_SIGN
	end

@ PETALBURG_WOODS_07 step 3 (row 3741): the sign by the ROUTE 104 North exit (11,8).
PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_SurveyPermit, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

@ Story dialogue rows 3714-3738 (2026-12-03/04, Claude drafts / Chase's lines).
@ Row 3734 (first entry only).
PetalburgWoods_Text_FrozenInEveningLight:
	.string "It feels like time has been frozen\n"
	.string "in evening light.$"

PetalburgWoods_Text_SlakothStatue:
	.string "It's a statue of a SLAKOTH.\p"
	.string "It looks like it's asking for\n"
	.string "an offering.\p"
	.string "Make an offering?$"

PetalburgWoods_Text_NotWhatTheForestNeeds:
	.string "You don't have what the forest\n"
	.string "needs.$"

@ Not on the sheet: the SLAKOTH is the player's only POKéMON, so it can't be left behind.
PetalburgWoods_Text_CantLeaveLastMon:
	.string "You can't leave your last\n"
	.string "POKéMON behind.$"

PetalburgWoods_Text_LeftSlakoth:
	.string "{PLAYER} left SLAKOTH\n"
	.string "at the statue.\p"
	.string "The trees ahead seem to have\n"
	.string "parted.$"

PetalburgWoods_Text_SlakothStatueContent:
	.string "The SLAKOTH statue looks\n"
	.string "content.$"

@ Row 3714 (line 1).
PetalburgWoods_Text_CelebiStatue:
	.string "The CELEBI statue has been\n"
	.string "smashed to pieces.\p"
	.string "Try to put it back together?$"

PetalburgWoods_Text_CelebiStatueSmashed:
	.string "The CELEBI statue has been\n"
	.string "smashed to pieces.$"

PetalburgWoods_Text_PuzzleContinue:
	.string "CONTINUE$"
PetalburgWoods_Text_PuzzleStartOver:
	.string "START OVER$"
PetalburgWoods_Text_PuzzleCancel:
	.string "CANCEL$"

@ Rows 3750-3751 (lines 2-3).
PetalburgWoods_Text_CelebiStatueSolved:
	.string "The CELEBI statue has been pieced\n"
	.string "back together.\p"
	.string "The forest feels a little calmer,\n"
	.string "but it's still sick.$"

@ Row 3756, moved: the EGG now appears in front of the TREE OF LIFE (playtest 2026-12-04 #4).
PetalburgWoods_Text_EggAppeared:
	.string "…Huh? An EGG has appeared in front\n"
	.string "of the TREE OF LIFE!$"

PetalburgWoods_Text_ReceivedEgg:
	.string "{PLAYER} received the EGG!$"

PetalburgWoods_Text_NoRoomForEgg:
	.string "There's no room to carry the EGG.$"

PetalburgWoods_Text_CelebiStatueRestored:
	.string "The CELEBI statue has been pieced\n"
	.string "back together.$"

PetalburgWoods_Text_TreeOfLife:
	.string "The TREE OF LIFE looks ashen.$"

PetalburgWoods_Text_BirchBreloomCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! I just got\n"
	.string "your picture of that BRELOOM.\p"
	.string "Wait… was that the TREE OF LIFE\n"
	.string "in the background?\p"
	.string "The red-glowing POKéMON must be\n"
	.string "targeting it…\p"
	.string "That's 2. Just one more!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

PetalburgWoods_Text_LogWorkerBlocked:
	.string "You won't get through here for\n"
	.string "a while.\p"
	.string "A couple of people just came\n"
	.string "running through, and this tree\l"
	.string "came crashing down right behind\l"
	.string "them!\p"
	.string "I'm trying to clear a path, but\n"
	.string "it's going to take some time.$"

PetalburgWoods_Text_LogWorkerCleared:
	.string "Finally got it cleared!\p"
	.string "I can hear shouting up ahead.\n"
	.string "Be careful!$"

@ LOG WORKER line 3, split around the fade.
PetalburgWoods_Text_LogWorkerAnotherOne:
	.string "Another one came down up here?\p"
	.string "Give me a minute…$"

PetalburgWoods_Text_LogWorkerWayIsClear:
	.string "There! The way to RUSTBORO\n"
	.string "is clear.$"

PetalburgWoods_Text_GruntHandItOver:
	.string "Hand it over!\n"
	.string "It doesn't belong to you!$"

PetalburgWoods_Text_GruntAKid:
	.string "…Huh? A kid?\n"
	.string "Stay out of this!$"

@ In-battle defeat line; the rest of his line 2 follows on the map.
PetalburgWoods_Text_GruntDefeat:
	.string "Ugh!$"

PetalburgWoods_Text_GruntRunsOff:
	.string "You have no idea what you just\n"
	.string "did.\p"
	.string "This messes up everything!$"

@ Scenes row 72 (DEVON sprite rule): this DEVON WORKER is a DEVON EXECUTIVE (red-suit DEVON sprite); lines unchanged.
PetalburgWoods_Text_DevonWorkerThanks:
	.string "DEVON EXECUTIVE: Thank you!\p"
	.string "I was surveying the trees when\n"
	.string "I felt the whole forest shudder.\p"
	.string "Then I saw that TEAM MAGMA creep\n"
	.string "trying to run away, so I went\l"
	.string "after him, and he turned on me!$"

PetalburgWoods_Text_DevonWorkerLeaves:
	.string "DEVON EXECUTIVE: That's my way out.\n"
	.string "I have to get back to RUSTBORO!$"

PetalburgWoods_Text_LogWorkerSpotsMewtwo:
	.string "Hey, kid! Look, over there in\n"
	.string "the trees!\p"
	.string "What is that thing?!$"

PetalburgWoods_Text_Mewtwo:
	.string "…$"

PetalburgWoods_Text_LogWorkerAfterMewtwo:
	.string "…Did you see that too?\p"
	.string "I think I need a break.$"

PetalburgWoods_Text_LyleNoMood:
	.string "With the forest like this, I'm in\n"
	.string "no mood to battle.$"

@ Trainer dialogue row 266 (first battle only).
PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "I got these POKéMON by headbutting\n"
	.string "a tree!\p"
	.string "Want to see how strong they are?$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "If you have a big BUG POKéMON,\n"
	.string "people respect you for it.$"

PetalburgWoods_Text_IWantRematch1:
	.string "I want a rematch when my BUG\n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_IWantRematch2:
	.string "I want a rematch when my BUG \n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "My BUG POKéMON have grown.\n"
	.string "I'll be popular again.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "You get to be popular if you have\n"
	.string "strong POKéMON, right?\l"
	.string "So, I've been training hard.$"

PetalburgWoods_Text_RarePokemon:
	.string "I've been searching this forest\n"
	.string "all day.\p"
	.string "I've seen a SCYTHER and a PINSIR,\n"
	.string "and once, a HERACROSS!\p"
	.string "They're really hard to find,\n"
	.string "so keep looking!$"

@ Story dialogue row 3713 (2026-12-03): the forest lost its spirit (replaces the hidden-items tip).
PetalburgWoods_Text_HiddenItemsExplanation:
	.string "I was on my way to the shrine\n"
	.string "when the whole forest just went\l"
	.string "quiet.\p"
	.string "The light changed and the leaves\n"
	.string "started drooping, right in front\l"
	.string "of me.\p"
	.string "It's like the forest just lost its\n"
	.string "spirit.$"

PetalburgWoods_Text_StatueShattered:
	.string "I think something has happened to\n"
	.string "the CELEBI statue!\p"
	.string "I heard a loud shattering noise.$"

PetalburgWoods_Text_SurveyPermit:
	.string "DEVON CORP SURVEY PERMIT$"
