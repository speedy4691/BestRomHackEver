@ BestRomHackEver Feature Plan Core #70: BIRCH's AIDE on every map with wild POKéMON (src/route_completion.c).
@ Story dialogue 3870-3872. RouteCompletion_GetStatus sets VAR_RESULT: 0 = not all caught, 1 = all caught and the
@ vitamin not given yet, 2 = given; STR_VAR_1 = caught, STR_VAR_2 = total, STR_VAR_3 / VAR_0x8004 = the vitamin.
RouteCompletion_EventScript_Aide::
	lock
	faceplayer
	special RouteCompletion_GetStatus
	goto_if_eq VAR_RESULT, 2, RouteCompletion_EventScript_Done
	goto_if_eq VAR_RESULT, 1, RouteCompletion_EventScript_Reward
	msgbox RouteCompletion_Text_Progress, MSGBOX_DEFAULT
	release
	end

RouteCompletion_EventScript_Reward::
	msgbox RouteCompletion_Text_AllCaught, MSGBOX_DEFAULT
	checkitemspace VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, RouteCompletion_EventScript_BagFull
	additem VAR_0x8004
	special RouteCompletion_ClaimReward
	playfanfare MUS_OBTAIN_ITEM
	message RouteCompletion_Text_Received
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	release
	end

RouteCompletion_EventScript_BagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

RouteCompletion_EventScript_Done::
	msgbox RouteCompletion_Text_Done, MSGBOX_DEFAULT
	release
	end

@ Story dialogue 3870
RouteCompletion_Text_Progress:
	.string "AIDE: PROF. BIRCH has me keeping\n"
	.string "track of the POKéMON here.\p"
	.string "You've caught {STR_VAR_1} of the {STR_VAR_2} kinds\n"
	.string "of POKéMON on this route.$"

@ Story dialogue 3871
RouteCompletion_Text_AllCaught:
	.string "AIDE: You've caught all {STR_VAR_2} kinds\n"
	.string "of POKéMON on this route!\p"
	.string "Here, PROF. BIRCH wanted you to\n"
	.string "have this.$"

RouteCompletion_Text_Received:
	.string "{PLAYER} received {STR_VAR_3}!$"

@ Story dialogue 3872
RouteCompletion_Text_Done:
	.string "AIDE: You've caught every POKéMON on\n"
	.string "this route. Nice work!$"
