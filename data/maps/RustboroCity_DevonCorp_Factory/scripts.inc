@ RUSTBORO_06 tour stop 1: the RARE CANDY factory (Story dialogue 3785). Plays once, when the player comes down the
@ lobby stairs with BILL (VAR_DEVON_TOUR_STATE 1). V14: BILL leads the player to the RARE CANDY machine, gives the
@ whole talk (the employee's line, row 3783, was folded into his), then walks to the far door with the player
@ following and the tour moves on to the servers. The employee is silent scenery.
RustboroCity_DevonCorp_Factory_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_Factory_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_Factory_OnFrame
	.byte 0

RustboroCity_DevonCorp_Factory_OnTransition:
	call_if_ne VAR_DEVON_TOUR_STATE, 1, RustboroCity_DevonCorp_Factory_EventScript_HideBill
	end

RustboroCity_DevonCorp_Factory_EventScript_HideBill::
	setflag FLAG_TEMP_11
	return

RustboroCity_DevonCorp_Factory_OnFrame:
	map_script_2 VAR_DEVON_TOUR_STATE, 1, RustboroCity_DevonCorp_Factory_EventScript_Tour
	.2byte 0

@ The engine walks the player one step down off the stairs (2,1) on arrival, to (2,2); BILL waits one step ahead (2,3).
RustboroCity_DevonCorp_Factory_EventScript_Tour::
	lockall
	delay 16
	applymovement LOCALID_DEVON_FACTORY_BILL, RustboroCity_DevonCorp_Factory_Movement_BillToMachine
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_Factory_Movement_PlayerToMachine
	waitmovement 0
	applymovement LOCALID_DEVON_FACTORY_BILL, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox RustboroCity_DevonCorp_Factory_Text_Bill, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEVON_FACTORY_BILL, RustboroCity_DevonCorp_Factory_Movement_BillExit
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_Factory_Movement_PlayerExit
	waitmovement 0
	removeobject LOCALID_DEVON_FACTORY_BILL
	setvar VAR_DEVON_TOUR_STATE, 2
	warp MAP_RUSTBORO_CITY_DEVON_CORP_SERVERS, 0
	waitstate
	releaseall
	end

@ BILL (2,3) -> (9,5), in front of the RARE CANDY machine. The player trails one step behind and ends at (8,5).
RustboroCity_DevonCorp_Factory_Movement_BillToMachine:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RustboroCity_DevonCorp_Factory_Movement_PlayerToMachine:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ BILL (9,5) -> the door to the servers (20,1). The player ends just below it (20,2).
RustboroCity_DevonCorp_Factory_Movement_BillExit:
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
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_Factory_Movement_PlayerExit:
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
	walk_up
	step_end

RustboroCity_DevonCorp_Factory_Text_Bill:
	.string "BILL: Every bit of EXP stored in\n"
	.string "BILL's PC ends up here.\p"
	.string "We condense it and press it into\n"
	.string "RARE CANDIES. Thousands every day!\p"
	.string "EXP is the new currency of the\n"
	.string "region, ever since we made it\l"
	.string "possible to store and distribute it.$"
