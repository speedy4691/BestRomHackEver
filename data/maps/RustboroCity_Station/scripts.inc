@ RUSTBORO_10: the HYPER TRAIN station. Lobby NPCs; ticket gates you tap the TRAINER CARD on (the gate tile
@ opens until you leave); a visible platform with an attendant. The train can't be ridden yet.
RustboroCity_Station_MapScripts::
	.byte 0

RustboroCity_Station_EventScript_TicketGate::
	lockall
	msgbox RustboroCity_Station_Text_TapCard, MSGBOX_DEFAULT
	playse SE_SUCCESS
	waitse
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	setmetatile VAR_TEMP_0, 8, 0x2F0, FALSE
	special DrawWholeMapView
	msgbox RustboroCity_Station_Text_GateOpened, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Station_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_HYPER_TRAIN_MAUVILLE_OPEN, RustboroCity_Station_EventScript_AttendantOpen
	msgbox RustboroCity_Station_Text_ServiceNotice, MSGBOX_DEFAULT
	release
	end

RustboroCity_Station_EventScript_AttendantOpen::
	msgbox RustboroCity_Station_Text_ServiceStartsLater, MSGBOX_DEFAULT
	release
	end

@ Service notice in the lobby (Story dialogue 3805), until the MAUVILLE line is back.
RustboroCity_Station_EventScript_ServiceNotice::
	lockall
	goto_if_set FLAG_HYPER_TRAIN_MAUVILLE_OPEN, RustboroCity_Station_EventScript_ServiceNoticeOpen
	msgbox RustboroCity_Station_Text_ServiceNotice, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Station_EventScript_ServiceNoticeOpen::
	msgbox RustboroCity_Station_Text_LineRunning, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Station_EventScript_Woman::
	msgbox RustboroCity_Station_Text_Woman, MSGBOX_NPC
	end

RustboroCity_Station_EventScript_Gentleman::
	msgbox RustboroCity_Station_Text_Gentleman, MSGBOX_NPC
	end

RustboroCity_Station_EventScript_Boy::
	msgbox RustboroCity_Station_Text_Boy, MSGBOX_NPC
	end

RustboroCity_Station_Text_TapCard:
	.string "{PLAYER} tapped the TRAINER CARD\n"
	.string "on the gate.$"

RustboroCity_Station_Text_GateOpened:
	.string "Beep! The gate opened.$"

RustboroCity_Station_Text_ServiceStartsLater:
	.string "ATTENDANT: The line to MAUVILLE has\n"
	.string "just reopened.\p"
	.string "Boarding starts soon. Please come\n"
	.string "back then!$"

RustboroCity_Station_Text_ServiceNotice:
	.string "Due to an issue on the tracks, hyper\n"
	.string "train service to MAUVILLE is\l"
	.string "temporarily interrupted.\p"
	.string "We apologize for the inconvenience.$"

RustboroCity_Station_Text_LineRunning:
	.string "RUSTBORO - MAUVILLE line:\n"
	.string "service has resumed.$"

RustboroCity_Station_Text_Woman:
	.string "No trains? But I have to get to\n"
	.string "MAUVILLE!$"

RustboroCity_Station_Text_Gentleman:
	.string "The trains are run from DEVON CORP\n"
	.string "HQ, just up the road.$"

RustboroCity_Station_Text_Boy:
	.string "The hyper train is so fast!$"
