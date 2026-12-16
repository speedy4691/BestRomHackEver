@ BestRomHackEver Feature Plan Core #66: the COMPANION found an item on a step (src/companion.c).
@ VAR_0x8004 = the item, VAR_0x8005 = TRUE if it went into the BAG (FALSE: that BAG pocket was full, item lost).
EventScript_CompanionFoundItem::
	lockall
	special Companion_BufferName
	bufferitemname STR_VAR_2, VAR_0x8004
	call_if_eq VAR_0x8006, TRUE, EventScript_CompanionFoundItemEmote
	goto_if_eq VAR_0x8005, FALSE, EventScript_CompanionFoundItemBagFull
	playfanfare MUS_OBTAIN_ITEM
	message Companion_Text_FoundItem
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	releaseall
	end

@ V14: a '!' over the companion before the message, so it's clear who found it (only when it's out on the map).
EventScript_CompanionFoundItemEmote::
	playse SE_PIN
	applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_ExclamationMark
	waitmovement 0
	return

EventScript_CompanionFoundItemBagFull::
	msgbox Companion_Text_FoundItemBagFull, MSGBOX_DEFAULT
	releaseall
	end

Companion_Text_FoundItem:
	.string "{STR_VAR_1} found a {STR_VAR_2}!\n"
	.string "It was put in the BAG.$"

Companion_Text_FoundItemBagFull:
	.string "{STR_VAR_1} found a {STR_VAR_2},\n"
	.string "but the BAG is full.$"
