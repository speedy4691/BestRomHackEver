RustboroCity_Flat3_3F_MapScripts::
	.byte 0

@ Story dialogue 3884.
RustboroCity_Flat3_3F_EventScript_View::
	msgbox RustboroCity_Flat3_3F_Text_View, MSGBOX_NPC
	end

RustboroCity_Flat3_3F_Text_View:
	.string "Best view in RUSTBORO up here.\p"
	.string "At night you can see the lights at\n"
	.string "DEVON HQ. They never turn off.$"

@ Story dialogue 3885: PSYDUCK for the player's WINGULL, lvl 10.
RustboroCity_Flat3_3F_EventScript_PsyduckTrader::
	lock
	faceplayer
	goto_if_set FLAG_RUSTBORO_FLAT3_TRADE_B_DONE, RustboroCity_Flat3_3F_EventScript_PsyduckTradeDone
	ingame_trade INGAME_TRADE_RUSTBORO_PSYDUCK, RustboroCity_Flat3_3F_Text_Trade, RustboroCity_Flat3_3F_EventScript_PsyduckDecline, RustboroCity_Flat3_3F_EventScript_PsyduckWrongMon, RustboroCity_Flat3_3F_Text_TradeDone
	setflag FLAG_RUSTBORO_FLAT3_TRADE_B_DONE
	release
	end

RustboroCity_Flat3_3F_EventScript_PsyduckDecline::
	msgbox RustboroCity_Flat3_3F_Text_Decline, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_3F_EventScript_PsyduckWrongMon::
	msgbox RustboroCity_Flat3_3F_Text_WrongMon, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_3F_EventScript_PsyduckTradeDone::
	msgbox RustboroCity_Flat3_3F_Text_TradeDone, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_3F_Text_Trade:
	.string "My roommate keeps a WINGULL, and it\n"
	.string "squawks at me every morning.\p"
	.string "I'd trade my PSYDUCK for one of my\n"
	.string "own, just to even the score.$"

RustboroCity_Flat3_3F_Text_Decline:
	.string "Fine. I'll keep losing.$"

RustboroCity_Flat3_3F_Text_WrongMon:
	.string "That's not a WINGULL.$"

RustboroCity_Flat3_3F_Text_TradeDone:
	.string "Now it's two against one. Wait...$"
