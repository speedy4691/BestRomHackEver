OldaleTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleTown_OnTransition
	.byte 0

OldaleTown_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	setflag FLAG_VISITED_OLDALE_TOWN
	setflag FLAG_HIDE_OLDALE_STEVE @ Opening 12: STEVE only appears during his CAMERA talk.
	@ Access gates row 2: VINNY blocks the west exit until he's beaten; he only battles once the red-eyed
	@ WURMPLE on Route 103 is photographed (before that: his vanilla lines).
	call_if_unset FLAG_DEFEATED_OLDALE_FOOTPRINTS_MAN, OldaleTown_EventScript_BlockWestEntrance
	call_if_unset FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_MoveMartEmployee
	call_if_set FLAG_DEFEATED_OLDALE_FOOTPRINTS_MAN, OldaleTown_EventScript_SetOldaleState
	end

@ VAR_OLDALE_TOWN_STATE 0 arms the blocked-path trigger at the west exit; 1 = VINNY beaten; 2 = STEVE's CAMERA
@ talk done (Opening 12, right after the VINNY battle).
OldaleTown_EventScript_SetOldaleState::
	setvar VAR_OLDALE_TOWN_STATE, 1
	goto_if_unset FLAG_STEVE_CAMERA_TALK_DONE, Common_EventScript_NopReturn
	setvar VAR_OLDALE_TOWN_STATE, 2
	return

OldaleTown_EventScript_BlockWestEntrance::
	setobjectxyperm LOCALID_FOOTPRINTS_MAN, 1, 11
	setobjectmovementtype LOCALID_FOOTPRINTS_MAN, MOVEMENT_TYPE_FACE_LEFT
	return

OldaleTown_EventScript_MoveMartEmployee::
	setobjectxyperm LOCALID_OLDALE_MART_EMPLOYEE, 13, 14
	setobjectmovementtype LOCALID_OLDALE_MART_EMPLOYEE, MOVEMENT_TYPE_FACE_DOWN
	return

OldaleTown_EventScript_TownSign::
	msgbox OldaleTown_Text_TownSign, MSGBOX_SIGN
	end

OldaleTown_EventScript_Girl::
	msgbox OldaleTown_Text_SavingMyProgress, MSGBOX_NPC
	end

OldaleTown_EventScript_MartEmployee::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_RareCandyBestSeller
	goto_if_set FLAG_TEMP_1, OldaleTown_EventScript_ExplainPotion
	setflag FLAG_TEMP_1
	playbgm MUS_FOLLOW_ME, FALSE
	msgbox OldaleTown_Text_IWorkAtPokemonMart, MSGBOX_DEFAULT
	closemessage
	switch VAR_FACING
	case DIR_SOUTH, OldaleTown_EventScript_GoToMartSouth
	case DIR_NORTH, OldaleTown_EventScript_GoToMartNorth
	case DIR_EAST, OldaleTown_EventScript_GoToMartEast
	end

OldaleTown_EventScript_GoToMartSouth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeSouth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerSouth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartNorth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeNorth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerNorth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartEast::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerEast
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeEast
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_ExplainPokemonMart::
	msgbox OldaleTown_Text_ThisIsAPokemonMart, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY @ Playtest 2026-12-02: a RARE CANDY instead of a POTION (same flag)
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_BagIsFull
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_POTION_OLDALE
	fadedefaultbgm
	release
	end

OldaleTown_EventScript_RareCandyBestSeller::
	msgbox OldaleTown_Text_RareCandyBestSeller, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_ExplainPotion::
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

OldaleTown_Movement_EmployeeEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeSouth:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_Unknown1:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerEast:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerSouth:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_Unknown2:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_EventScript_FootprintsMan::
	lock
	faceplayer
	setvar VAR_TEMP_2, 0 @ Opening 12: talked to (VINNY at 1,11), not stopped at the exit trigger
	goto_if_set FLAG_DEFEATED_OLDALE_FOOTPRINTS_MAN, OldaleTown_EventScript_NotBlockingPath
	goto_if_set FLAG_PHOTOGRAPHED_ROUTE103_WURMPLE, OldaleTown_EventScript_BattleVinny
	msgbox OldaleTown_Text_DiscoveredFootprints, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

OldaleTown_EventScript_BlockedPath::
	lockall
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerStepBack
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_BackUp
	waitmovement 0
	setvar VAR_TEMP_2, 1 @ Opening 12: the battle started at the exit trigger (STEVE's path depends on it)
	goto_if_set FLAG_PHOTOGRAPHED_ROUTE103_WURMPLE, OldaleTown_EventScript_BattleVinny
	msgbox OldaleTown_Text_WaitDontComeInHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_ReturnToOriginalPosition
	waitmovement 0
	releaseall
	end

@ ARTIST VINNY (Trainers row 1830): stops the player at the exit, or when talked to. Losing is a normal
@ whiteout and he blocks again next time. Winning opens the exit: he stays where he is (at the exit trigger he
@ has already stepped back to 2,10, east of the player; when talked to he's at 1,11, beside the open row 10),
@ so no step aside is needed. Next visit he's at his usual spot (8,9) from the map data.
OldaleTown_EventScript_BattleVinny::
	msgbox OldaleTown_Text_VinnyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_OLDALE_FOOTPRINTS_MAN, OldaleTown_Text_VinnyDefeat
	setflag FLAG_DEFEATED_OLDALE_FOOTPRINTS_MAN
	setvar VAR_OLDALE_TOWN_STATE, 1
	goto OldaleTown_EventScript_SteveCameraTalk
	end

@ Opening 12 (playtest 2026-12-02): right after VINNY is beaten, STEVE comes out of his house (House1, door 5,7),
@ walks to the player, explains the CAMERA and goes back in. The player is in one of 4 spots, and STEVE takes a
@ fixed path for each that never crosses VINNY or the player:
@  - exit trigger (VAR_TEMP_2 = 1): player 1,10, VINNY 2,10 -> STEVE stops below the player at 1,11.
@  - talked to VINNY (at 1,11) from 1,10 -> STEVE stops at 2,10 (east of the player).
@  - talked to VINNY from 2,11 -> STEVE stops at 3,11 (east of the player).
@  - talked to VINNY from 0,11 -> STEVE stops at 0,10 (above the player).
OldaleTown_EventScript_SteveCameraTalk::
	goto_if_set FLAG_STEVE_CAMERA_TALK_DONE, OldaleTown_EventScript_SteveCameraTalkDone
	getplayerxy VAR_0x8004, VAR_0x8005
	msgbox OldaleTown_Text_SteveWaitUp, MSGBOX_DEFAULT
	closemessage
	opendoor 5, 7
	waitdooranim
	clearflag FLAG_HIDE_OLDALE_STEVE
	addobject LOCALID_OLDALE_STEVE
	applymovement LOCALID_OLDALE_STEVE, Common_Movement_WalkDown
	waitmovement 0
	closedoor 5, 7
	waitdooranim
	goto_if_eq VAR_TEMP_2, 1, OldaleTown_EventScript_StevePathBelow
	goto_if_eq VAR_0x8004, 2, OldaleTown_EventScript_StevePathRow11
	goto_if_eq VAR_0x8004, 0, OldaleTown_EventScript_StevePathAbove
	goto OldaleTown_EventScript_StevePathRow10
	end

OldaleTown_EventScript_StevePathBelow::
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveToBelow
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call OldaleTown_EventScript_SteveTalk
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveFromBelow
	goto OldaleTown_EventScript_SteveGoHome
	end

OldaleTown_EventScript_StevePathRow10::
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveToRow10
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call OldaleTown_EventScript_SteveTalk
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveFromRow10
	goto OldaleTown_EventScript_SteveGoHome
	end

OldaleTown_EventScript_StevePathRow11::
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveToRow11
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call OldaleTown_EventScript_SteveTalk
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveFromRow11
	goto OldaleTown_EventScript_SteveGoHome
	end

OldaleTown_EventScript_StevePathAbove::
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveToAbove
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call OldaleTown_EventScript_SteveTalk
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveFromAbove
	goto OldaleTown_EventScript_SteveGoHome
	end

@ Story dialogue row 3662 (playtest 2026-12-03): the talk ends by registering STEVE in the POKéNAV.
OldaleTown_EventScript_SteveTalk::
	msgbox OldaleTown_Text_SteveCameraTalk, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox OldaleTown_Text_RegisteredSteve, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_STEVE_MATCH_CALL
	msgbox OldaleTown_Text_SteveSayHi, MSGBOX_DEFAULT
	closemessage
	return

@ Every path back ends at 5,8, below the door.
OldaleTown_EventScript_SteveGoHome::
	waitmovement 0
	opendoor 5, 7
	waitdooranim
	applymovement LOCALID_OLDALE_STEVE, OldaleTown_Movement_SteveEnterHouse
	waitmovement 0
	removeobject LOCALID_OLDALE_STEVE
	closedoor 5, 7
	waitdooranim
	setflag FLAG_STEVE_CAMERA_TALK_DONE
OldaleTown_EventScript_SteveCameraTalkDone::
	setvar VAR_OLDALE_TOWN_STATE, 2
	releaseall
	end

OldaleTown_Movement_SteveToBelow:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

OldaleTown_Movement_SteveFromBelow:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_SteveToRow10:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	face_left
	step_end

OldaleTown_Movement_SteveFromRow10:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

OldaleTown_Movement_SteveToRow11:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	face_left
	step_end

OldaleTown_Movement_SteveFromRow11:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_SteveToAbove:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

OldaleTown_Movement_SteveFromAbove:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

OldaleTown_Movement_SteveEnterHouse:
	walk_up
	set_invisible
	step_end

OldaleTown_Text_SteveWaitUp:
	.string "STEVE: {PLAYER}! Wait up!$"

OldaleTown_Text_SteveCameraTalk:
	.string "STEVE: BIRCH BOI told me you got your\n"
	.string "first picture. Nice work!\p"
	.string "There's more to that CAMERA than\n"
	.string "research, you know.\p"
	.string "Once you've taken a picture of a\n"
	.string "POKéMON, you'll know more about every\l"
	.string "one of that kind you meet after.\p"
	.string "In battle, press SELECT to see its\n"
	.string "nature and ability.\p"
	.string "Take a good picture and you'll see\n"
	.string "its IVs (how strong it could get)\l"
	.string "too.\p"
	.string "The better your picture, the better\n"
	.string "the ones you find, and they'll be\l"
	.string "easier to catch too!\p"
	.string "Here, take my number.\n"
	.string "Call me if you have any questions!$"

OldaleTown_Text_RegisteredSteve:
	.string "Registered STEVE in the POKéNAV.$"

OldaleTown_Text_SteveSayHi:
	.string "STEVE: Say hi to BIRCH BOI for me!$"

OldaleTown_EventScript_NotBlockingPath::
	msgbox OldaleTown_Text_FinishedSketchingFootprints, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Rival::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_0x8009, 0
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger1::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger2::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger3::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_ShowRivalMessage::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, FEMALE, OldaleTown_EventScript_ShowBrendanMessage
	end

OldaleTown_EventScript_ShowMayMessage::
	msgbox OldaleTown_Text_MayLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_ShowBrendanMessage::
	msgbox OldaleTown_Text_BrendanLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_RivalFinish::
	closemessage
	call_if_eq VAR_0x8009, 0, OldaleTown_EventScript_DoExitMovement1
	call_if_eq VAR_0x8009, 1, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	removeobject LOCALID_OLDALE_RIVAL
	setvar VAR_OLDALE_RIVAL_STATE, 2
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	releaseall
	end

OldaleTown_EventScript_DoExitMovement1::
	goto_if_ne VAR_FACING, DIR_SOUTH, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_EventScript_DoExitMovement2::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_WatchRivalExit
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer2:
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer3:
	face_left
	step_end

OldaleTown_Movement_RivalExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OldaleTown_Movement_WatchRivalExit:
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerStepBack:
	delay_8
	walk_right
	step_end

OldaleTown_Movement_BackUp:
	walk_fast_up
	walk_in_place_faster_left
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

OldaleTown_Movement_ReturnToOriginalPosition:
	walk_down
	walk_left
	step_end

OldaleTown_Text_SavingMyProgress:
	.string "DEVON CORP is hiring in RUSTBORO\n"
	.string "again.\p"
	.string "They pay really well, but nobody\n"
	.string "ever says what they're working on.$"

OldaleTown_Text_RareCandyBestSeller:
	.string "RARE CANDIES are our best seller.\p"
	.string "DEVON CORP makes them from the EXP\n"
	.string "in BILL's PC, you know.\p"
	.string "They're not cheap, though!$"

OldaleTown_Text_IWorkAtPokemonMart:
	.string "Hi!\n"
	.string "I work at a POKéMON MART.\p"
	.string "Can I get you to come with me?$"

OldaleTown_Text_ThisIsAPokemonMart:
	.string "This is a POKéMON MART.\n"
	.string "Just look for our blue roof.\p"
	.string "We sell a variety of goods including\n"
	.string "POKé BALLS for catching POKéMON.\p"
	.string "Here, I'd like you to have this as\n"
	.string "a promotional item.$"

OldaleTown_Text_PotionExplanation:
	.string "A RARE CANDY raises a POKéMON's\n"
	.string "level by one.\p"
	.string "We sell them too, but they're\n"
	.string "not cheap!$"

OldaleTown_Text_WaitDontComeInHere:
	.string "Aaaaah! Wait!\n"
	.string "Please don't come in here.\p"
	.string "I just discovered the footprints of\n"
	.string "a rare POKéMON!\p"
	.string "Wait until I finish sketching\n"
	.string "them, okay?$"

OldaleTown_Text_DiscoveredFootprints:
	.string "I just discovered the footprints of\n"
	.string "a rare POKéMON!\p"
	.string "Wait until I finish sketching\n"
	.string "them, okay?$"

OldaleTown_Text_FinishedSketchingFootprints:
	.string "I finished sketching the footprints of\n"
	.string "a rare POKéMON.\p"
	.string "But it turns out they were only my\n"
	.string "own footprints…$"

OldaleTown_Text_MayLetsGoBack:
	.string "MAY: {PLAYER}{KUN}!\n"
	.string "Over here!\l"
	.string "Let's hurry home!$"

OldaleTown_Text_BrendanLetsGoBack:
	.string "BRENDAN: I'm heading back to my dad's\n"
	.string "LAB now.\l"
	.string "{PLAYER}, you should hustle back, too.$"

OldaleTown_Text_TownSign:
	.string "OLDALE TOWN\n"
	.string "“A town so small you kind of can't\l"
	.string "believe it would self-sustain.”$"


OldaleTown_Text_VinnyIntro:
	.string "Hey buddy, good art takes time, so why\n"
	.string "don't you just buzz off…\p"
	.string "Ah, you know what… screw it, we are\n"
	.string "battling!$"

OldaleTown_Text_VinnyDefeat:
	.string "Maybe I should go into finance\n"
	.string "instead…$"
