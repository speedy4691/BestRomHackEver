@ RUSTBORO_11: the DEVON CORP HQ lobby is open before the badge. Everything past it (the stairs up to the tour
@ rooms: factory, servers, control room, 2F offices) is blocked until BILL's tour starts (VAR_DEVON_TOUR_STATE).
@ V14 (RUSTBORO_06): the tour starts here. The player comes in the front door behind BILL (VAR_DEVON_TOUR_STATE 1)
@ and follows him across the lobby and down the stairs to the RARE CANDY factory. The lobby staff stand still
@ for the walk so nobody wanders into the path.
RustboroCity_DevonCorp_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_1F_OnFrame
	.byte 0

RustboroCity_DevonCorp_1F_OnTransition:
	call_if_eq VAR_DEVON_TOUR_STATE, 0, RustboroCity_DevonCorp_1F_EventScript_BlockStairs
	call_if_ne VAR_DEVON_TOUR_STATE, 1, RustboroCity_DevonCorp_1F_EventScript_HideBill
	call_if_eq VAR_DEVON_TOUR_STATE, 1, RustboroCity_DevonCorp_1F_EventScript_FreezeStaff
	end

RustboroCity_DevonCorp_1F_EventScript_HideBill::
	setflag FLAG_TEMP_11
	return

RustboroCity_DevonCorp_1F_EventScript_FreezeStaff::
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_DEVON_CORP_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_DEVON_CORP_KID, MOVEMENT_TYPE_FACE_RIGHT
	return

RustboroCity_DevonCorp_1F_OnFrame:
	map_script_2 VAR_DEVON_TOUR_STATE, 1, RustboroCity_DevonCorp_1F_EventScript_TourWalk
	.2byte 0

@ The player stands in the front door (5,8) with BILL one step ahead (5,7).
RustboroCity_DevonCorp_1F_EventScript_TourWalk::
	lockall
	delay 16
	applymovement LOCALID_DEVON_1F_BILL, RustboroCity_DevonCorp_1F_Movement_BillToStairs
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_PlayerToStairs
	waitmovement 0
	removeobject LOCALID_DEVON_1F_BILL
	warp MAP_RUSTBORO_CITY_DEVON_CORP_FACTORY, 0
	waitstate
	releaseall
	end

@ BILL (5,7) -> the stairs (14,1). The player trails one step behind and ends just below them (14,2).
RustboroCity_DevonCorp_1F_Movement_BillToStairs:
	walk_up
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
	walk_up
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_1F_Movement_PlayerToStairs:
	walk_up
	walk_up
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
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_1F_EventScript_Employee::
	msgbox RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct, MSGBOX_NPC
	end

RustboroCity_DevonCorp_1F_EventScript_StairGuard::
	lock
	faceplayer
	goto_if_ne VAR_DEVON_TOUR_STATE, 0, RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome
	msgbox RustboroCity_DevonCorp_1F_Text_StaffAndToursOnly, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Receptionist::
	lock
	faceplayer
	goto_if_set FLAG_DEVON_TOUR_DONE, RustboroCity_DevonCorp_1F_EventScript_ReceptionistWelcome
	msgbox RustboroCity_DevonCorp_1F_Text_ToursForBadgeHolders, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_ReceptionistWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Visitor::
	msgbox RustboroCity_DevonCorp_1F_Text_Visitor, MSGBOX_NPC
	end

RustboroCity_DevonCorp_1F_EventScript_Kid::
	msgbox RustboroCity_DevonCorp_1F_Text_Kid, MSGBOX_NPC
	end

RustboroCity_DevonCorp_1F_Text_ToursForBadgeHolders:
	.string "RECEPTIONIST: Welcome to DEVON CORP!\p"
	.string "Tours are for badge holders.$"

RustboroCity_DevonCorp_1F_Text_StaffAndToursOnly:
	.string "Sorry, only DEVON staff and tour\n"
	.string "guests past this point.$"

RustboroCity_DevonCorp_1F_Text_Visitor:
	.string "I'm here for a job interview.\n"
	.string "Wish me luck!$"

RustboroCity_DevonCorp_1F_Text_Kid:
	.string "My mom works upstairs!\n"
	.string "She says it's really busy up there.$"

RustboroCity_DevonCorp_1F_EventScript_BlockStairs::
	setobjectxyperm LOCALID_DEVON_CORP_STAIR_GUARD, 14, 2
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_DOWN
	return

RustboroCity_DevonCorp_1F_EventScript_RocksMetalDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_ProductsDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_ProductDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp:
	.string "Hello and welcome to the DEVON\n"
	.string "CORPORATION.\p"
	.string "We're proud producers of items and\n"
	.string "medicine that enhance your life.$"

RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct:
	.string "Hey, those RUNNING SHOES!\n"
	.string "They're one of our products!\p"
	.string "It makes me happy when I see someone\n"
	.string "using something we made.$"

RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere:
	.string "Hi, there!\n"
	.string "You're always welcome here!$"

RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay:
	.string "Samples of rocks and metal are\n"
	.string "displayed in the glass case.\p"
	.string "There's a panel with some writing\n"
	.string "on it…\p"
	.string "“DEVON CORPORATION got its start as\n"
	.string "a producer of stones from quarries.\p"
	.string "“The company also produced iron from\n"
	.string "filings in the sand.\p"
	.string "“From that humble start as a producer\n"
	.string "of raw materials, DEVON developed.\p"
	.string "“DEVON is now a manufacturer of a wide\n"
	.string "range of industrial products.”$"

RustboroCity_DevonCorp_1F_Text_ProductDisplay:
	.string "Prototypes and test products fill\n"
	.string "the glass display case.\p"
	.string "There's a panel with a description…\p"
	.string "“In addition to industrial products,\n"
	.string "DEVON now markets sundries and\l"
	.string "pharmaceuticals for better lifestyles.\p"
	.string "“Recently, DEVON has begun marketing\n"
	.string "tools for POKéMON TRAINERS, including\l"
	.string "POKé BALLS and POKéNAV systems.”$"

