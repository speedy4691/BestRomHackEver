RustboroCity_House6_MapScripts::
	.byte 0

@ Story dialogue 3850: HORSEA for the player's SLAKOTH. Decline and wrong-POKéMON lines aren't in the sheet (Claude drafts).
RustboroCity_House6_EventScript_HorseaTrader::
	lock
	faceplayer
	goto_if_set FLAG_RUSTBORO_HORSEA_TRADE_DONE, RustboroCity_House6_EventScript_HorseaTradeDone
	ingame_trade INGAME_TRADE_RUSTBORO_HORSEA, RustboroCity_House6_Text_Trade, RustboroCity_House6_EventScript_HorseaDecline, RustboroCity_House6_EventScript_HorseaWrongMon, RustboroCity_House6_Text_TradeDone
	setflag FLAG_RUSTBORO_HORSEA_TRADE_DONE
	release
	end

RustboroCity_House6_EventScript_HorseaDecline::
	msgbox RustboroCity_House6_Text_Decline, MSGBOX_DEFAULT
	release
	end

RustboroCity_House6_EventScript_HorseaWrongMon::
	msgbox RustboroCity_House6_Text_WrongMon, MSGBOX_DEFAULT
	release
	end

RustboroCity_House6_EventScript_HorseaTradeDone::
	msgbox RustboroCity_House6_Text_TradeDone, MSGBOX_DEFAULT
	release
	end

RustboroCity_House6_Text_Trade:
	.string "I've always wanted a SLAKOTH. They look\n"
	.string "so relaxed.\p"
	.string "Would you trade me one for my HORSEA?$"

RustboroCity_House6_Text_Decline:
	.string "That's all right, dear.$"

RustboroCity_House6_Text_WrongMon:
	.string "That's not a SLAKOTH, dear.$"

RustboroCity_House6_Text_TradeDone:
	.string "Look at it nap! Thank you, dear.$"

@ RUSTBORO NPC pool (Scenes row 84 (13)).
RustboroCity_House6_EventScript_HouseNPC_12::
	msgbox RustboroCity_House6_Text_HouseNPC_12, MSGBOX_NPC
	end

RustboroCity_House6_Text_HouseNPC_12:
	.string "Glowing red POKéMON? I saw one on the\n"
	.string "roof last night.\p"
	.string "My husband says I was dreaming.$"

RustboroCity_House6_EventScript_HouseNPC_19::
	msgbox RustboroCity_House6_Text_HouseNPC_19, MSGBOX_NPC
	end

RustboroCity_House6_Text_HouseNPC_19:
	.string "I remember when DEVON CORP just made\n"
	.string "POKé BALLS.\p"
	.string "Then those two scientists showed up\n"
	.string "from KANTO, and everything changed.$"
