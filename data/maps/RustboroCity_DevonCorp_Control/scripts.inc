@ RUSTBORO_06 tour stop 3: the hyper train control room (Story dialogue 3789). Plays once, when the player arrives
@ from the servers with BILL (VAR_DEVON_TOUR_STATE 3). V14: BILL leads the player in front of the control desk,
@ gives the whole talk (the employee's line, row 3788, was folded into his), then walks to the door to the 2F
@ offices with the player following. The employee is silent scenery.
RustboroCity_DevonCorp_Control_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_Control_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_Control_OnFrame
	.byte 0

RustboroCity_DevonCorp_Control_OnTransition:
	call_if_ne VAR_DEVON_TOUR_STATE, 3, RustboroCity_DevonCorp_Control_EventScript_HideBill
	end

RustboroCity_DevonCorp_Control_EventScript_HideBill::
	setflag FLAG_TEMP_11
	return

RustboroCity_DevonCorp_Control_OnFrame:
	map_script_2 VAR_DEVON_TOUR_STATE, 3, RustboroCity_DevonCorp_Control_EventScript_Tour
	.2byte 0

@ The engine walks the player one step down off the doorway (4,1) on arrival, to (4,2); BILL waits one step ahead (4,3).
RustboroCity_DevonCorp_Control_EventScript_Tour::
	lockall
	delay 16
	applymovement LOCALID_DEVON_CONTROL_BILL, RustboroCity_DevonCorp_Control_Movement_BillToDesk
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_Control_Movement_PlayerToDesk
	waitmovement 0
	applymovement LOCALID_DEVON_CONTROL_BILL, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox RustboroCity_DevonCorp_Control_Text_Bill, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEVON_CONTROL_BILL, RustboroCity_DevonCorp_Control_Movement_BillExit
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_Control_Movement_PlayerExit
	waitmovement 0
	removeobject LOCALID_DEVON_CONTROL_BILL
	setvar VAR_DEVON_TOUR_STATE, 4
	warp MAP_RUSTBORO_CITY_DEVON_CORP_2F, 1
	waitstate
	releaseall
	end

@ BILL (4,3) -> (10,3), in front of the control desk. The player trails one step behind and ends at (9,3).
RustboroCity_DevonCorp_Control_Movement_BillToDesk:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RustboroCity_DevonCorp_Control_Movement_PlayerToDesk:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ BILL (10,3) -> the door to the 2F offices (13,1). The player ends just below it (13,2).
RustboroCity_DevonCorp_Control_Movement_BillExit:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_Control_Movement_PlayerExit:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

RustboroCity_DevonCorp_Control_Text_Bill:
	.string "BILL: The hyper train is free for\n"
	.string "everyone. Just tap your TRAINER\l"
	.string "CARD at the gate.\p"
	.string "Six out of ten people in HOENN work\n"
	.string "for DEVON CORP.\p"
	.string "If DEVON CORP stopped, HOENN would\n"
	.string "stop with it.\p"
	.string "That's why we take such good care of\n"
	.string "everyone.$"
