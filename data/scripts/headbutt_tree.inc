@ BestRomHackEver Feature Plan Core #56: headbutt trees. Any metatile with behavior MB_HEADBUTT_TREE runs this
@ when the player faces it and presses A (src/field_control_avatar.c). No move, TM or badge needed: the lead POKéMON
@ headbutts it. 70% (the map's headbutt_mons encounter_rate in wild_encounters.json) starts a wild battle from that
@ table, otherwise "There must not be any POKéMON in this tree." The tree can be headbutted again right away.
EventScript_HeadbuttTree::
	lockall
	msgbox Text_HeadbuttTreeAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_HeadbuttTreeEnd
	callnative Headbutt_BufferLeadMonName
	msgbox Text_HeadbuttTreeUsed, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HEADBUTT
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 0  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	special HeadbuttWildEncounter
	goto_if_eq VAR_RESULT, FALSE, EventScript_HeadbuttTreeNothing
	waitstate
	releaseall
	end

EventScript_HeadbuttTreeNothing::
	msgbox Text_HeadbuttTreeNothing, MSGBOX_DEFAULT
EventScript_HeadbuttTreeEnd::
	closemessage
	releaseall
	end

Text_HeadbuttTreeAsk:
	.string "This tree looks like it could be\n"
	.string "HEADBUTTED.\p"
	.string "Headbutt it?$"

@ Not on the sheet: says which POKéMON did it.
Text_HeadbuttTreeUsed:
	.string "{STR_VAR_1} headbutted the tree!$"

Text_HeadbuttTreeNothing:
	.string "There must not be any POKéMON\n"
	.string "in this tree.$"
