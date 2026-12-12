PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_WallysHouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	.byte 0

@ Scenes 56 (PETALBURG_01 rework 2, lore 2026-12-11): WALLY and his MOM are both inside from the start. Until WALLY
@ is beaten, entering plays his scene (VAR_TEMP_1 0); losing is a normal whiteout and it plays again next time.
@ His object is hidden by his trainer flag (FLAG_DEFEATED_WALLY_PETALBURG) once he's beaten.
PetalburgCity_WallysHouse_OnTransition:
	call_if_defeated TRAINER_WALLY_PETALBURG, PetalburgCity_WallysHouse_EventScript_WallyGone
	end

PetalburgCity_WallysHouse_EventScript_WallyGone::
	setvar VAR_TEMP_1, 1
	return

@ NPCs row 1818 (2026-11-30): WALLY's dad is deleted. In vanilla he gave HM03 SURF here after NORMAN's gym
@ (VAR_PETALBURG_CITY_STATE 4); that state now just moves on so the town scene can't loop. SURF needs a new giver.
PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_SkipSurfScene
	map_script_2 VAR_TEMP_1, 0, PetalburgCity_WallysHouse_EventScript_WallyScene
	.2byte 0

PetalburgCity_WallysHouse_EventScript_SkipSurfScene::
	setvar VAR_PETALBURG_CITY_STATE, 5
	end

@ WALLY (4,5) is across the table from his MOM. The player comes in on the left door tile (3,7). He turns ('!'),
@ walks up in front of the player, says his intro and battles (TRAINER_WALLY_PETALBURG, team unchanged), then
@ storms out through the other door tile. Post-battle line right after the battle (Trainer dialogue 545 col F).
PetalburgCity_WallysHouse_EventScript_WallyScene::
	lockall
	applymovement LOCALID_WALLYS_HOUSE_WALLY, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_WALLYS_HOUSE_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WALLYS_HOUSE_WALLY, Common_Movement_Delay48
	waitmovement 0
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 4, PetalburgCity_WallysHouse_EventScript_WallyApproachStraight
	call_if_ne VAR_0x8004, 4, PetalburgCity_WallysHouse_EventScript_WallyApproachLeft
	msgbox PetalburgCity_WallysHouse_Text_WallyIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_WALLY_PETALBURG, PetalburgCity_WallysHouse_Text_WallyDefeat
	msgbox PetalburgCity_WallysHouse_Text_WallyPostBattle, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 4, PetalburgCity_WallysHouse_EventScript_WallyStormOutLeft
	call_if_ne VAR_0x8004, 4, PetalburgCity_WallysHouse_EventScript_WallyStormOutRight
	playse SE_EXIT
	removeobject LOCALID_WALLYS_HOUSE_WALLY
	@ Same state the GYM scene used to set (PROF. BIRCH's rating checks it isn't 0).
	setvar VAR_PETALBURG_GYM_STATE, 2
	setvar VAR_TEMP_1, 1
	releaseall
	end

PetalburgCity_WallysHouse_EventScript_WallyApproachStraight::
	applymovement LOCALID_WALLYS_HOUSE_WALLY, Common_Movement_WalkDown
	waitmovement 0
	return

PetalburgCity_WallysHouse_EventScript_WallyApproachLeft::
	applymovement LOCALID_WALLYS_HOUSE_WALLY, PetalburgCity_WallysHouse_Movement_WallyApproachLeft
	waitmovement 0
	return

PetalburgCity_WallysHouse_EventScript_WallyStormOutLeft::
	applymovement LOCALID_WALLYS_HOUSE_WALLY, PetalburgCity_WallysHouse_Movement_WallyStormOutLeft
	waitmovement 0
	return

PetalburgCity_WallysHouse_EventScript_WallyStormOutRight::
	applymovement LOCALID_WALLYS_HOUSE_WALLY, PetalburgCity_WallysHouse_Movement_WallyStormOutRight
	waitmovement 0
	return

PetalburgCity_WallysHouse_Movement_WallyApproachLeft:
	walk_left
	walk_down
	step_end

PetalburgCity_WallysHouse_Movement_WallyStormOutLeft:
	walk_fast_left
	walk_fast_down
	step_end

PetalburgCity_WallysHouse_Movement_WallyStormOutRight:
	walk_fast_right
	walk_fast_down
	step_end

@ Story dialogue 3695: she can't be talked to before the WALLY battle (it plays as soon as the player comes in).
PetalburgCity_WallysHouse_EventScript_WallysMom::
	goto_if_defeated TRAINER_WALLY_PETALBURG, PetalburgCity_WallysHouse_EventScript_WallysMomTalk
	end

PetalburgCity_WallysHouse_EventScript_WallysMomTalk::
	msgbox PetalburgCity_WallysHouse_Text_SorryAboutWally, MSGBOX_NPC
	end

@ Trainer dialogue 545.
PetalburgCity_WallysHouse_Text_WallyIntro:
	.string "WALLY: Ugh, who let you in?\p"
	.string "My dad made me travel all the way to\n"
	.string "PETALBURG to catch my first POKéMON…\l"
	.string "so stupid.\p"
	.string "I'm WALLY, BILL's son.\n"
	.string "As in BILL's PC.\p"
	.string "Get out of my face!$"

PetalburgCity_WallysHouse_Text_WallyDefeat:
	.string "Ugh, I didn't have time to load up on\n"
	.string "RARE CANDIES and train this dumb\l"
	.string "RALTS.$"

PetalburgCity_WallysHouse_Text_WallyPostBattle:
	.string "WALLY: Whatever, I'm going back to\n"
	.string "RUSTBORO.$"

@ Story dialogue 3695 (playtest 2026-12-12 wording).
PetalburgCity_WallysHouse_Text_SorryAboutWally:
	.string "WALLY's MOM: I'm sorry about WALLY.\p"
	.string "He hates visiting PETALBURG.\n"
	.string "He says it's so “backwards.”\p"
	.string "But I love it here. It's so peaceful\n"
	.string "and quiet compared to the metropolis\l"
	.string "of RUSTBORO.$"
