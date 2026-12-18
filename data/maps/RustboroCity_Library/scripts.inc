@ RUSTBORO_13 (Scenes rows 70-71): the RUSTBORO LIBRARY. RULES aisles on the left (15 books), HISTORY
@ shelves on the right (4), reading tables in the middle, the RESTRICTED SECTION behind locked bars at the
@ back, the LIBRARIAN's desk and the RARE SIGHTINGS bulletin by the door. Each shelf tile is one book
@ (src/library.c); books read are logged on the NOTEBOOK's LIBRARY page.
RustboroCity_Library_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_Library_OnTransition
	.byte 0

RustboroCity_Library_OnTransition:
	setflag FLAG_VISITED_RUSTBORO_LIBRARY @ V15: the NOTEBOOK's LIBRARY page shows up from now on
	end

RustboroCity_Library_EventScript_Librarian::
	lock
	faceplayer
	goto_if_set FLAG_LIBRARY_GATE_TRIED, RustboroCity_Library_EventScript_LibrarianRestricted
	msgbox RustboroCity_Library_Text_Librarian, MSGBOX_DEFAULT
	release
	end

RustboroCity_Library_EventScript_LibrarianRestricted::
	msgbox RustboroCity_Library_Text_LibrarianRestricted, MSGBOX_DEFAULT
	release
	end

@ Story dialogue 3796.
RustboroCity_Library_EventScript_DevonEmployee::
	msgbox RustboroCity_Library_Text_DevonEmployee, MSGBOX_NPC
	end

RustboroCity_Library_EventScript_Gate::
	lockall
	msgbox RustboroCity_Library_Text_Gate, MSGBOX_DEFAULT
	setflag FLAG_LIBRARY_GATE_TRIED
	releaseall
	end

@ LIB_BULLETIN: built in src/library.c (today's sightings).
RustboroCity_Library_EventScript_Bulletin::
	lockall
	special Library_ShowBulletin
	waitmessage
	waitbuttonpress
	releaseall
	end

RustboroCity_Library_EventScript_Book_CAPS::
	setvar VAR_0x8004, LIBRARY_BOOK_CAPS
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_DEX::
	setvar VAR_0x8004, LIBRARY_BOOK_DEX
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_NATURES_IVS::
	setvar VAR_0x8004, LIBRARY_BOOK_NATURES_IVS
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_EVS::
	setvar VAR_0x8004, LIBRARY_BOOK_EVS
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_CAMERA::
	setvar VAR_0x8004, LIBRARY_BOOK_CAMERA
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_PHOTO_GRADES::
	setvar VAR_0x8004, LIBRARY_BOOK_PHOTO_GRADES
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_TIME::
	setvar VAR_0x8004, LIBRARY_BOOK_TIME
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_ENCOUNTERS_101::
	setvar VAR_0x8004, LIBRARY_BOOK_ENCOUNTERS_101
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_TRADE::
	setvar VAR_0x8004, LIBRARY_BOOK_TRADE
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_REBATTLE::
	setvar VAR_0x8004, LIBRARY_BOOK_REBATTLE
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_PHYS_SPEC::
	setvar VAR_0x8004, LIBRARY_BOOK_PHYS_SPEC
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_CATCHING::
	setvar VAR_0x8004, LIBRARY_BOOK_CATCHING
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_TRAINER_BATTLES::
	setvar VAR_0x8004, LIBRARY_BOOK_TRAINER_BATTLES
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_HEADBUTT::
	setvar VAR_0x8004, LIBRARY_BOOK_HEADBUTT
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_LEGENDS::
	setvar VAR_0x8004, LIBRARY_BOOK_LEGENDS
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_CELEBI::
	setvar VAR_0x8004, LIBRARY_BOOK_CELEBI
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_E4::
	setvar VAR_0x8004, LIBRARY_BOOK_E4
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_PC::
	setvar VAR_0x8004, LIBRARY_BOOK_PC
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_PICKUP::
	setvar VAR_0x8004, LIBRARY_BOOK_PICKUP
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_Book_TIDES::
	setvar VAR_0x8004, LIBRARY_BOOK_TIDES
	goto RustboroCity_Library_EventScript_ReadBook
	end

@ Library_ReadBook opens the book's text box, or returns FALSE if the book is checked out (its unlock flag
@ isn't set yet).
RustboroCity_Library_EventScript_Book_MOON::
	setvar VAR_0x8004, LIBRARY_BOOK_MOON
	goto RustboroCity_Library_EventScript_ReadBook
	end

RustboroCity_Library_EventScript_ReadBook::
	lockall
	special Library_ReadBook
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Library_EventScript_CheckedOut
	waitmessage
	waitbuttonpress
	releaseall
	end

RustboroCity_Library_EventScript_CheckedOut::
	msgbox RustboroCity_Library_Text_CheckedOut, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Library_Text_Librarian:
	.string "LIBRARIAN: Welcome to the RUSTBORO\n"
	.string "LIBRARY.\p"
	.string "This building has been standing here\n"
	.string "long before these fancy skyscrapers\l"
	.string "and hyper trains.\p"
	.string "Every shelf holds one book. Read as\n"
	.string "many as you like.\p"
	.string "Anything you read gets noted in your\n"
	.string "NOTEBOOK, so you can look it up again\l"
	.string "later.$"

RustboroCity_Library_Text_LibrarianRestricted:
	.string "LIBRARIAN: The restricted section?\p"
	.string "Those books are very old, and very\n"
	.string "fragile.\p"
	.string "Maybe someday, dear.$"

RustboroCity_Library_Text_Gate:
	.string "RESTRICTED SECTION\p"
	.string "Authorized readers only.\p"
	.string "The gate is locked.$"

RustboroCity_Library_Text_CheckedOut:
	.string "This book has been checked out.$"

RustboroCity_Library_Text_DevonEmployee:
	.string "I come here on my lunch break.\p"
	.string "It's nice to read something that isn't a\n"
	.string "DEVON CORP manual.$"
