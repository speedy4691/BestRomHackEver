@ V15 (Scenes row 77): RUSTBORO's DEPARTMENT STORE. Placeholder: LILYCOVE's 1F layout, one greeter, no stock or
@ other floors yet. Not a DEVON CORP building.
RustboroCity_DepartmentStore_MapScripts::
	.byte 0

RustboroCity_DepartmentStore_EventScript_Greeter::
	msgbox RustboroCity_DepartmentStore_Text_Greeter, MSGBOX_NPC
	end

RustboroCity_DepartmentStore_Text_Greeter:
	.string "Welcome to the RUSTBORO DEPARTMENT\n"
	.string "STORE!\p"
	.string "We're still stocking the shelves.\n"
	.string "Please come back soon!$"
