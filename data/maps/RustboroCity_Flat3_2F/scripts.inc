RustboroCity_Flat3_2F_MapScripts::
	.byte 0

@ Story dialogue 3881.
RustboroCity_Flat3_2F_EventScript_Coder::
	msgbox RustboroCity_Flat3_2F_Text_Coder, MSGBOX_NPC
	end

RustboroCity_Flat3_2F_Text_Coder:
	.string "I write code for the hyper train's\n"
	.string "ticket gates.\p"
	.string "Every tap of a TRAINER CARD goes into\n"
	.string "a log somewhere. I just make sure the\l"
	.string "gate opens.$"

@ Story dialogue 3882: ODDISH for the player's SHROOMISH, lvl 10.
RustboroCity_Flat3_2F_EventScript_OddishTrader::
	lock
	faceplayer
	goto_if_set FLAG_RUSTBORO_FLAT3_TRADE_A_DONE, RustboroCity_Flat3_2F_EventScript_OddishTradeDone
	ingame_trade INGAME_TRADE_RUSTBORO_ODDISH, RustboroCity_Flat3_2F_Text_Trade, RustboroCity_Flat3_2F_EventScript_OddishDecline, RustboroCity_Flat3_2F_EventScript_OddishWrongMon, RustboroCity_Flat3_2F_Text_TradeDone
	setflag FLAG_RUSTBORO_FLAT3_TRADE_A_DONE
	release
	end

RustboroCity_Flat3_2F_EventScript_OddishDecline::
	msgbox RustboroCity_Flat3_2F_Text_Decline, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_2F_EventScript_OddishWrongMon::
	msgbox RustboroCity_Flat3_2F_Text_WrongMon, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_2F_EventScript_OddishTradeDone::
	msgbox RustboroCity_Flat3_2F_Text_TradeDone, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat3_2F_Text_Trade:
	.string "I've been looking for a SHROOMISH for\n"
	.string "my garden box.\p"
	.string "Would you trade me one for my ODDISH?$"

RustboroCity_Flat3_2F_Text_Decline:
	.string "Oh, okay. Let me know if you change\n"
	.string "your mind.$"

RustboroCity_Flat3_2F_Text_WrongMon:
	.string "That's not a SHROOMISH.$"

RustboroCity_Flat3_2F_Text_TradeDone:
	.string "Look, it's already eating the soil.\n"
	.string "Thanks!$"

@ Story dialogue 3883.
RustboroCity_Flat3_2F_EventScript_Kid::
	msgbox RustboroCity_Flat3_2F_Text_Kid, MSGBOX_NPC
	end

RustboroCity_Flat3_2F_Text_Kid:
	.string "My big sister got into the trainer\n"
	.string "school.\p"
	.string "Mom put her acceptance letter on the\n"
	.string "fridge. And on the door. And in the\l"
	.string "hallway.$"
