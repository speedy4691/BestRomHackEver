Route104_PrettyPetalFlowerShop_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route104_PrettyPetalFlowerShop_OnTransition
	.byte 0

Route104_PrettyPetalFlowerShop_OnTransition:
	setflag FLAG_LANDMARK_FLOWER_SHOP
	goto_if_unset FLAG_MET_PRETTY_PETAL_SHOP_OWNER, Route104_PrettyPetalFlowerShop_EventScript_MoveShopOwner
	goto_if_unset FLAG_BADGE03_GET, Route104_PrettyPetalFlowerShop_EventScript_MoveShopOwner
	setflag FLAG_TEMP_1
	end

Route104_PrettyPetalFlowerShop_EventScript_MoveShopOwner::
	setobjectxyperm LOCALID_FLOWER_SHOP_OWNER, 4, 6
	end

@ Playtest 2026-12-04 #3: the shop is going under (the WOODS sickness reaches the shop before the player can, so
@ these are the only lines). Owner: only her bankruptcy line (no BERRY talk, no decoration shop); she still counts
@ as met (that moves her behind the counter after badge 3).
Route104_PrettyPetalFlowerShop_EventScript_ShopOwner::
	lock
	faceplayer
	setflag FLAG_MET_PRETTY_PETAL_SHOP_OWNER
	msgbox Route104_PrettyPetalFlowerShop_Text_OwnerPanics, MSGBOX_DEFAULT
	release
	end

@ Story dialogue 3760: gives the WAILMER PAIL with new lines, then repeats only her last line.
Route104_PrettyPetalFlowerShop_EventScript_WailmerPailGirl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WAILMER_PAIL, Route104_PrettyPetalFlowerShop_EventScript_WailmerPailGirlAfter
	msgbox Route104_PrettyPetalFlowerShop_Text_UselessToMeNow, MSGBOX_DEFAULT
	giveitem ITEM_WAILMER_PAIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WAILMER_PAIL
Route104_PrettyPetalFlowerShop_EventScript_WailmerPailGirlAfter::
	msgbox Route104_PrettyPetalFlowerShop_Text_GrowBerriesElsewhere, MSGBOX_DEFAULT
	release
	end

@ Story dialogue 3761 area: no daily BERRY any more, just her line about the power line.
Route104_PrettyPetalFlowerShop_EventScript_RandomBerryGirl::
	msgbox Route104_PrettyPetalFlowerShop_Text_ElectricPokemonMovedIn, MSGBOX_NPC
	end

Route104_PrettyPetalFlowerShop_Text_UselessToMeNow:
	.string "Well, looks like this is useless\n"
	.string "to me now.$"

Route104_PrettyPetalFlowerShop_Text_GrowBerriesElsewhere:
	.string "Hopefully you can find somewhere\n"
	.string "else that can grow BERRIES.$"

Route104_PrettyPetalFlowerShop_Text_ElectricPokemonMovedIn:
	.string "First all the electric POKéMON\n"
	.string "moved in out back when we installed\l"
	.string "the power line, and now this?$"

Route104_PrettyPetalFlowerShop_Text_OwnerPanics:
	.string "Oh no, oh no…\p"
	.string "All our flowers and BERRIES come\n"
	.string "from the soil by PETALBURG WOODS,\l"
	.string "and it's all wilting!\p"
	.string "If this keeps up, we'll be bankrupt\n"
	.string "in no time!$"

