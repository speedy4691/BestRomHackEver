RustboroCity_Flat2_2F_MapScripts::
	.byte 0

RustboroCity_Flat2_2F_EventScript_OldMan::
	msgbox RustboroCity_Flat2_2F_Text_DevonWasTinyInOldDays, MSGBOX_NPC
	end

RustboroCity_Flat2_2F_EventScript_NinjaBoy::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_PREMIER_BALL_RUSTBORO, RustboroCity_Flat2_2F_EventScript_GavePremierBall
	msgbox RustboroCity_Flat2_2F_Text_MyDaddyMadeThisYouCanHaveIt, MSGBOX_DEFAULT
	giveitem ITEM_PREMIER_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_PREMIER_BALL_RUSTBORO
	release
	end

RustboroCity_Flat2_2F_EventScript_GavePremierBall::
	msgbox RustboroCity_Flat2_2F_Text_GoingToWorkAtDevonToo, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat2_2F_Text_DevonWasTinyInOldDays:
	.string "Way back in the old days, DEVON was just\n"
	.string "a teeny, tiny company.$"

RustboroCity_Flat2_2F_Text_MyDaddyMadeThisYouCanHaveIt:
	.string "My daddy's working at the CORPORATION.\p"
	.string "My daddy made this!\n"
	.string "But I can't use it, so you can have it.$"

RustboroCity_Flat2_2F_Text_GoingToWorkAtDevonToo:
	.string "My daddy's working at the CORPORATION.\p"
	.string "When I grow up, I'm going to work for\n"
	.string "DEVON, too.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_Flat2_2F_EventScript_HouseNPC_16::
	msgbox RustboroCity_Flat2_2F_Text_HouseNPC_16, MSGBOX_NPC
	end

RustboroCity_Flat2_2F_Text_HouseNPC_16:
	.string "When I grow up I'm going to work at\n"
	.string "DEVON CORP and make RARE CANDIES!\p"
	.string "They must taste amazing.$"

RustboroCity_Flat2_2F_EventScript_HouseNPC_09::
	msgbox RustboroCity_Flat2_2F_Text_HouseNPC_09, MSGBOX_NPC
	end

RustboroCity_Flat2_2F_Text_HouseNPC_09:
	.string "I moved here from FALLARBOR for a\n"
	.string "DEVON CORP job.\p"
	.string "The pay's great, but I miss the ash\n"
	.string "falling like snow.$"
