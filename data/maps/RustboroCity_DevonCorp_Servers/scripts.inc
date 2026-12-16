@ RUSTBORO_06 tour stop 2: the PC servers (Story dialogue 3787). Plays once, when the player arrives from the
@ factory with BILL (VAR_DEVON_TOUR_STATE 2). V14: BILL leads the player between the server racks, gives the
@ whole talk (the employee's line, row 3786, was folded into his), then walks to the door to the hyper train
@ control room with the player following. The employee is silent scenery.
RustboroCity_DevonCorp_Servers_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_Servers_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_Servers_OnFrame
	.byte 0

RustboroCity_DevonCorp_Servers_OnTransition:
	call_if_ne VAR_DEVON_TOUR_STATE, 2, RustboroCity_DevonCorp_Servers_EventScript_HideBill
	end

RustboroCity_DevonCorp_Servers_EventScript_HideBill::
	setflag FLAG_TEMP_11
	return

RustboroCity_DevonCorp_Servers_OnFrame:
	map_script_2 VAR_DEVON_TOUR_STATE, 2, RustboroCity_DevonCorp_Servers_EventScript_Tour
	.2byte 0

@ The engine walks the player one step down off the doorway (4,1) on arrival, to (4,2); BILL waits one step ahead (4,3).
RustboroCity_DevonCorp_Servers_EventScript_Tour::
	lockall
	delay 16
	applymovement LOCALID_DEVON_SERVERS_BILL, RustboroCity_DevonCorp_Servers_Movement_BillToRacks
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_Servers_Movement_PlayerToRacks
	waitmovement 0
	applymovement LOCALID_DEVON_SERVERS_BILL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox RustboroCity_DevonCorp_Servers_Text_Bill, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEVON_SERVERS_BILL, RustboroCity_DevonCorp_Servers_Movement_BillExit
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_Servers_Movement_PlayerExit
	waitmovement 0
	removeobject LOCALID_DEVON_SERVERS_BILL
	setvar VAR_DEVON_TOUR_STATE, 3
	warp MAP_RUSTBORO_CITY_DEVON_CORP_CONTROL, 0
	waitstate
	releaseall
	end

@ BILL (4,3) -> (7,6), in the aisle between the racks. The player trails one step behind and ends at (7,5).
RustboroCity_DevonCorp_Servers_Movement_BillToRacks:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	step_end

RustboroCity_DevonCorp_Servers_Movement_PlayerToRacks:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

@ BILL (7,6) -> the door to the control room (13,1), round the player. The player ends just below it (13,2).
RustboroCity_DevonCorp_Servers_Movement_BillExit:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_Servers_Movement_PlayerExit:
	walk_down
	walk_right
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

RustboroCity_DevonCorp_Servers_Text_Bill:
	.string "BILL: These servers run every one of\n"
	.string "my PCs in HOENN.\p"
	.string "Over a million TRAINERS log in\n"
	.string "every day.\p"
	.string "DEVON CORP used to make POKé BALLS\n"
	.string "and not much else.\p"
	.string "When OAK and I joined, we turned it\n"
	.string "into what you see today.\p"
	.string "The PC, RARE CANDIES, the hyper\n"
	.string "train, the school… All of it came\l"
	.string "after us.$"
