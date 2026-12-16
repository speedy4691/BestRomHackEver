@ RUSTBORO_10: the HYPER TRAIN station. Lobby NPCs; ticket gates you tap the TRAINER CARD on (the gate tile
@ opens until you leave); a visible platform with an attendant. No train runs yet.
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
	msgbox RustboroCity_Station_Text_ServiceStartsLater, MSGBOX_NPC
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
	.string "ATTENDANT: The hyper train isn't\n"
	.string "running yet.\p"
	.string "Service starts later.\n"
	.string "Please come back then!$"

RustboroCity_Station_Text_Woman:
	.string "I can't wait for the hyper train\n"
	.string "to open.$"

RustboroCity_Station_Text_Gentleman:
	.string "The trains are run from DEVON CORP\n"
	.string "HQ, just up the road.$"

RustboroCity_Station_Text_Boy:
	.string "The train is gonna be so fast!$"
