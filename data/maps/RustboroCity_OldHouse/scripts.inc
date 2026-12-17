@ The player's old house (Scenes row 86), empty and for sale. The loose floorboard (2F, the bedroom) is a placeholder for a later clue
@ (Story dialogue 3860).
RustboroCity_OldHouse_MapScripts::
	.byte 0

RustboroCity_OldHouse_EventScript_Boxes::
	msgbox RustboroCity_OldHouse_Text_Boxes, MSGBOX_SIGN
	end

RustboroCity_OldHouse_Text_Boxes:
	.string "Some leftover moving boxes. They're\n"
	.string "empty.$"

RustboroCity_OldHouse_EventScript_Desk::
	msgbox RustboroCity_OldHouse_Text_Desk, MSGBOX_SIGN
	end

RustboroCity_OldHouse_Text_Desk:
	.string "A dusty desk. Nobody's used it in a\n"
	.string "while.$"

RustboroCity_OldHouse_EventScript_Note::
	msgbox RustboroCity_OldHouse_Text_Note, MSGBOX_SIGN
	end

RustboroCity_OldHouse_Text_Note:
	.string "FOR SALE.$"

RustboroCity_OldHouse_EventScript_Floorboard::
	msgbox RustboroCity_OldHouse_Text_Floorboard, MSGBOX_SIGN
	end

RustboroCity_OldHouse_Text_Floorboard:
	.string "One of the floorboards is loose. There's\n"
	.string "nothing under it.$"
