Route104_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route104_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route104_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, Route104_OnTransition
	.byte 0

@ Scenes ROUTE104_SICK_EDGE: once the player has been in the sick WOODS, ~25% of the trees near it turn ashen, some
@ flowers by the WOMAN die and two BERRY patches wither (tile list in src/data/route104_sickness.h). The BERRY
@ trees on those patches use FLAG_SEEN_WOODS_FROZEN_TIME_TEXT as their hide flag, so their BERRIES are gone too.
Route104_OnLoad:
	callnative DragonGate_ApplyState
	call_if_set FLAG_SEEN_WOODS_FROZEN_TIME_TEXT, Route104_EventScript_ApplySickness
	end

Route104_EventScript_ApplySickness::
	callnative Route104_ApplySickness
	return

@ The withered BERRY plots (only reachable once their BERRY trees are hidden).
Route104_EventScript_AshenSoil::
	goto_if_unset FLAG_SEEN_WOODS_FROZEN_TIME_TEXT, Route104_EventScript_AshenSoilEnd
	msgbox Route104_Text_AshenSoil, MSGBOX_SIGN
Route104_EventScript_AshenSoilEnd::
	end

@ Scenes ROUTE104_POWER_TRANSFORMER (row 3759).
Route104_EventScript_PowerTransformer::
	msgbox Route104_Text_PowerTransformer, MSGBOX_SIGN
	end

Route104_OnFrame:
	map_script_2 VAR_BOARD_BRINEY_BOAT_STATE, 1, Route104_EventScript_StartSailToDewford
	map_script_2 VAR_TEMP_3, 1, Route104_EventScript_RedrawDragonGate
	.2byte 0

Route104_EventScript_StartSailToDewford::
	lockall
	goto Route104_EventScript_SailToDewford
	end

Route104_OnTransition:
	setvar VAR_TEMP_3, 1
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY @ V17: he waits in SLATEPORT's harbor now, and so does his boat
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	call Common_EventScript_SetupRivalGfxId
	call Route104_EventScript_TrySetRivalPos
	end

Route104_EventScript_TrySetRivalPos::
	goto_if_ge VAR_BOARD_BRINEY_BOAT_STATE, 1, Route104_EventScript_DontSetRivalPos
	goto_if_set FLAG_MET_RIVAL_RUSTBORO, Route104_EventScript_DontSetRivalPos
	goto_if_unset FLAG_REGISTER_RIVAL_POKENAV, Route104_EventScript_DontSetRivalPos
	setobjectxyperm LOCALID_ROUTE104_RIVAL, 17, 52
	return

Route104_EventScript_DontSetRivalPos::
	return

Route104_EventScript_Rival::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_ROUTE104_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	goto Route104_EventScript_RivalEncounter

Route104_EventScript_RivalTrigger::
	lockall
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 10
	addobject LOCALID_ROUTE104_RIVAL
	clearflag FLAG_HIDE_ROUTE_104_RIVAL
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerBackUp
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalExitBrineysCottage
	waitmovement 0
	delay 20
	setvar VAR_0x8008, 0
	call RustboroCity_EventScript_PlayRivalMusic
	playse SE_PIN
	applymovement LOCALID_ROUTE104_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Common_Movement_Delay48
	waitmovement 0
	goto Route104_EventScript_RivalEncounter

@ Unused, shares script with Rustboro encounter instead
Route104_EventScript_PlayRivalMusic::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route104_EventScript_PlayMayMusic
	goto_if_eq VAR_RESULT, FEMALE, Route104_EventScript_PlayBrendanMusic
	return

Route104_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

Route104_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

Route104_EventScript_RivalEncounter::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route104_EventScript_MayEncounter
	goto_if_eq VAR_RESULT, FEMALE, Route104_EventScript_BrendanEncounter
	end

Route104_EventScript_MayEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_ROUTE_104, Route104_EventScript_MayDefeated
	goto_if_set FLAG_REGISTER_RIVAL_POKENAV, Route104_EventScript_MayAskToBattle
	setflag FLAG_REGISTER_RIVAL_POKENAV
	msgbox Route104_Text_MayWeShouldRegister, MSGBOX_DEFAULT
	closemessage
	call_if_unset FLAG_ENABLE_RIVAL_MATCH_CALL, Route104_EventScript_RegisterMay
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerFaceRival
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalWalkSlowLeft
	msgbox Route104_Text_MayHowsYourPokedex, MSGBOX_DEFAULT
	closemessage
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_ROUTE104_RIVAL
	msgbox Route104_Text_MayMinesDecentLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleMay
	msgbox Route104_Text_MayHaventRaisedPokemon, MSGBOX_DEFAULT
	call Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_Movement_RivalWalkSlowLeft:
	walk_slow_left
	step_end

Route104_Movement_RivalApproachPlayer:
	walk_down
	face_right
	step_end

Route104_Movement_PlayerFaceRival:
	delay_4
	walk_in_place_faster_left
	step_end

Route104_EventScript_MayAskToBattle::
	msgbox Route104_Text_MayLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleMay
	msgbox Route104_Text_MayHaventRaisedPokemon, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_BattleMay::
	msgbox Route104_Text_MayIntro, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, Route104_EventScript_BattleMayTreecko
	case 1, Route104_EventScript_BattleMayTorchic
	case 2, Route104_EventScript_BattleMayMudkip
	end

Route104_EventScript_MayDefeated::
	msgbox Route104_Text_MayPostBattle, MSGBOX_DEFAULT
	call_if_eq VAR_0x8008, 0, Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_EventScript_RestoreMusic::
	savebgm MUS_DUMMY
	fadedefaultbgm
	return

Route104_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TREECKO, Route104_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_MayDefeated
	end

Route104_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TORCHIC, Route104_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_MayDefeated
	end

Route104_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_MUDKIP, Route104_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_MayDefeated
	end

Route104_EventScript_BrendanEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_ROUTE_104, Route104_EventScript_BrendanDefeated
	goto_if_set FLAG_REGISTER_RIVAL_POKENAV, Route104_EventScript_BrendanAskToBattle
	setflag FLAG_REGISTER_RIVAL_POKENAV
	msgbox Route104_Text_BrendanWeShouldRegister, MSGBOX_DEFAULT
	closemessage
	call_if_unset FLAG_ENABLE_RIVAL_MATCH_CALL, Route104_EventScript_RegisterBrendan
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerFaceRival
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalWalkSlowLeft
	msgbox Route104_Text_BrendanHowsYourPokedex, MSGBOX_DEFAULT
	closemessage
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_ROUTE104_RIVAL
	msgbox Route104_Text_BrendanDoingGreatLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleBrendan
	msgbox Route104_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	call Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_EventScript_BrendanAskToBattle::
	msgbox Route104_Text_BrendanLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleBrendan
	msgbox Route104_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_BattleBrendan::
	msgbox Route104_Text_BrendanIntro, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, Route104_EventScript_BattleBrendanTreecko
	case 1, Route104_EventScript_BattleBrendanTorchic
	case 2, Route104_EventScript_BattleBrendanMudkip
	end

Route104_EventScript_BrendanDefeated::
	msgbox Route104_Text_BrendanPostBattle, MSGBOX_DEFAULT
	call_if_eq VAR_0x8008, 0, Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TREECKO, Route104_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_BrendanDefeated
	end

Route104_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TORCHIC, Route104_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_BrendanDefeated
	end

Route104_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_MUDKIP, Route104_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_BrendanDefeated
	end

Route104_Movement_PlayerBackUp:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

Route104_Movement_RivalExitBrineysCottage:
	walk_down
	step_end

Route104_EventScript_ExpertF::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104, Route104_EventScript_ReceivedBerry
	msgbox Route104_Text_PlantBerriesInSoilTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_CHESTO_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104
	msgbox Route104_Text_TrainersOftenMakeMonHoldBerries, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_ReceivedBerry::
	msgbox Route104_Text_TrainersOftenMakeMonHoldBerries, MSGBOX_DEFAULT
	release
	end


@ Rows 3745-3746: BERRIES at the forest edge, before and after the WOODS get sick.
Route104_EventScript_Girl1::
	goto_if_set FLAG_SEEN_WOODS_FROZEN_TIME_TEXT, Route104_EventScript_Girl1Sick
	msgbox Route104_Text_BerriesGrowWell, MSGBOX_NPC
	end

Route104_EventScript_Girl1Sick::
	msgbox Route104_Text_BerriesShriveled, MSGBOX_NPC
	end

Route104_EventScript_BugCatcher::
	msgbox Route104_Text_WhatsItLikeAtBottomOfSea, MSGBOX_NPC @ was MSGBOX_SIGN (staring at the sea); he now turns to talk
	end

Route104_EventScript_BrineysCottageSign::
	msgbox Route104_Text_MrBrineysCottage, MSGBOX_SIGN
	end

Route104_EventScript_RouteSignPetalburg::
	msgbox Route104_Text_RouteSignPetalburg, MSGBOX_SIGN
	end

Route104_EventScript_RouteSignRustboro::
	msgbox Route104_Text_RouteSignRustboro, MSGBOX_SIGN
	end

Route104_EventScript_FlowerShopSign::
	msgbox Route104_Text_PrettyPetalFlowShop, MSGBOX_SIGN
	end

Route104_EventScript_TrainerTipsDoubleBattles::
	msgbox Route104_Text_TrainerTipsDoubleBattles, MSGBOX_SIGN
	end

@ Row 3742: BOY_1 (27,63) stands on the row where the player enters from PETALBURG, so he's the first NPC they meet.
Route104_EventScript_Boy1::
	msgbox Route104_Text_CelebiProtectsForest, MSGBOX_NPC
	end

@ Rows 3743-3744: her vanilla line until the WOODS get sick, then the dying flowers.
Route104_EventScript_Woman::
	goto_if_set FLAG_SEEN_WOODS_FROZEN_TIME_TEXT, Route104_EventScript_WomanSick
	msgbox Route104_Text_OnlyThrowBallAtWildPokemon, MSGBOX_NPC
	end

Route104_EventScript_WomanSick::
	msgbox Route104_Text_FlowersDying, MSGBOX_NPC
	end

@ Story dialogue (Route104_EventScript_Boy2): no TM BULLET SEED any more; the BERRIES he'd spit are gone.
Route104_EventScript_Boy2::
	msgbox Route104_Text_BerriesWiltedAndDisappeared, MSGBOX_NPC
	end

Route104_Text_BerriesWiltedAndDisappeared:
	.string "I was going to show you how to spit\n"
	.string "BERRY seeds…\p"
	.string "But all the BERRIES around here just\n"
	.string "wilted and disappeared!$"

@ Story dialogue 3762 (Core #60): the beach girl is a treasure hunter and gives the METAL DETECTOR (the renamed
@ ITEMFINDER, ITEM_DOWSING_MACHINE).
Route104_EventScript_Girl2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_METAL_DETECTOR, Route104_EventScript_Girl2FoundTreasure
	msgbox Route104_Text_ImATreasureHunter, MSGBOX_DEFAULT
	giveitem_msg Route104_Text_ReceivedMetalDetector, ITEM_DOWSING_MACHINE, 1, MUS_OBTAIN_ITEM
	setflag FLAG_RECEIVED_METAL_DETECTOR
	msgbox Route104_Text_MetalDetectorWalkSlowly, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Girl2FoundTreasure::
	msgbox Route104_Text_FoundAnyTreasure, MSGBOX_DEFAULT
	release
	end

Route104_Text_CelebiProtectsForest:
	.string "That forest up ahead is\n"
	.string "PETALBURG WOODS.\p"
	.string "They say CELEBI protects it, and\n"
	.string "that's why it's always so green.$"

Route104_Text_FlowersDying:
	.string "The flowers by the forest were\n"
	.string "blooming this morning.\p"
	.string "Now look at them.\n"
	.string "They're all dying!$"

Route104_Text_BerriesGrowWell:
	.string "BERRIES grow so well here at the\n"
	.string "edge of the forest.\p"
	.string "Something about the soil, I think!$"

Route104_Text_BerriesShriveled:
	.string "The BERRIES here have all\n"
	.string "shriveled up…\p"
	.string "And nothing I plant will grow.$"

Route104_Text_AshenSoil:
	.string "The soil here looks ashen.\n"
	.string "Nothing will grow in it.$"

Route104_Text_PowerTransformer:
	.string "The POWER TRANSFORMER is\n"
	.string "humming…\p"
	.string "There's a small label on it:\n"
	.string "DEVON CORP.$"

Route104_EventScript_SailToDewford::
	setobjectsubpriority LOCALID_ROUTE104_BRINEY, MAP_ROUTE104, 0
	setobjectsubpriority LOCALID_PLAYER, MAP_ROUTE104, 0
	applymovement LOCALID_ROUTE104_BRINEY, Route104_Movement_BrineyBoardBoat
	waitmovement 0
	removeobject LOCALID_ROUTE104_BRINEY
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerBoardBoat
	waitmovement 0
	hideobjectat LOCALID_PLAYER, MAP_ROUTE104
	call Common_EventScript_PlayBrineysBoatMusic
	goto_if_set FLAG_ENABLE_NORMAN_MATCH_CALL, Route104_EventScript_SailToDewfordNoCall
	goto_if_unset FLAG_ENABLE_NORMAN_MATCH_CALL, Route104_EventScript_SailToDewfordDadCalls
	end

Route104_EventScript_SailToDewfordNoCall::
	applymovement LOCALID_ROUTE104_BOAT, Route104_Movement_SailToDewford
	applymovement LOCALID_PLAYER, Route104_Movement_SailToDewford
	waitmovement 0
	goto Route104_EventScript_ArriveInDewford

Route104_EventScript_SailToDewfordDadCalls::
	applymovement LOCALID_ROUTE104_BOAT, Route104_Movement_SailToDewfordBeforeDadCalls
	applymovement LOCALID_PLAYER, Route104_Movement_SailToDewfordBeforeDadCalls
	waitmovement 0
	pokenavcall Route104_Text_DadPokenavCall
	waitmessage
	@ Opening: Norman isn't the player's dad, so he isn't registered here (Story dialogue row 3459).
	closemessage
	delay 30
	applymovement LOCALID_PLAYER, Route104_Movement_SailToDewfordAfterDadCalls
	applymovement LOCALID_ROUTE104_BOAT, Route104_Movement_SailToDewfordAfterDadCalls, MAP_ROUTE104
	waitmovement LOCALID_ROUTE104_BOAT, MAP_ROUTE104
	waitmovement 0
	goto Route104_EventScript_ArriveInDewford

Route104_EventScript_ArriveInDewford::
	delay 50
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerExitBoat
	waitmovement 0
	call Common_EventScript_StopBrineysBoatMusic
	showobjectat LOCALID_PLAYER, MAP_DEWFORD_TOWN
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerMoveForBriney
	waitmovement 0
	setobjectxyperm LOCALID_DEWFORD_BRINEY, 12, 8
	addobject LOCALID_DEWFORD_BRINEY
	setobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN, 0
	clearflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	applymovement LOCALID_DEWFORD_BRINEY, Route104_Movement_BrineyExitBoat
	waitmovement 0
	addobject LOCALID_DEWFORD_BOAT
	clearflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	call Common_EventScript_StopBrineysBoatMusic
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	hideobjectat LOCALID_ROUTE104_BOAT, MAP_ROUTE104
	copyvar VAR_BRINEY_LOCATION, VAR_0x8008
	resetobjectsubpriority LOCALID_PLAYER, MAP_ROUTE104
	resetobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN
	copyobjectxytoperm LOCALID_DEWFORD_BRINEY
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 0
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, Route104_EventScript_DeliverLetterReminder
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, Route104_EventScript_LandedInDewford
	end

Route104_EventScript_DeliverLetterReminder::
	msgbox Route104_Text_LandedInDewfordDeliverLetter, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_LandedInDewford::
	msgbox DewfordTown_Text_BrineyLandedInDewford, MSGBOX_DEFAULT
	releaseall
	end

Route104_Movement_SailToDewfordBeforeDadCalls:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

Route104_Movement_SailToDewfordAfterDadCalls:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_down
	walk_down
	step_end

Route104_Movement_SailToDewford:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_down
	walk_down
	step_end

Route104_Movement_PlayerBoardBoat:
	walk_left
	walk_down
	walk_down
	step_end

Route104_Movement_PlayerExitBoat:
	walk_down
	step_end

Route104_Movement_PlayerMoveForBriney:
	walk_down
	walk_left
	walk_in_place_faster_right
	step_end

Route104_Movement_BrineyBoardBoat:
	walk_down
	walk_down
	step_end

Route104_Movement_BrineyExitBoat:
	walk_down
	walk_in_place_faster_left
	step_end

Route104_EventScript_Ivan::
	trainerbattle_single TRAINER_IVAN, Route104_Text_IvanIntro, Route104_Text_IvanDefeat
	msgbox Route104_Text_IvanPostBattle, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Billy::
	trainerbattle_single TRAINER_BILLY, Route104_Text_BillyIntro, Route104_Text_BillyDefeat
	msgbox Route104_Text_BillyPostBattle, MSGBOX_AUTOCLOSE
	end

@ Playtest 2026-12-04 #4: HALEY, CINDY and DARIAN say their rare-POKeMON line right after the first battle (the
@ battle's continue script, before the player can move) and, when talked to later, before "Want to battle again?"
@ (NO just ends). Regular trainers never register for Match Call, so the vanilla register/rematch branches are gone.
Route104_EventScript_Haley::
	goto_if_defeated TRAINER_HALEY_1, Route104_EventScript_HaleyBeaten
	trainerbattle_single TRAINER_HALEY_1, Route104_Text_HaleyIntro, Route104_Text_HaleyDefeat, Route104_EventScript_HaleyAfterBattle
	release
	end

Route104_EventScript_HaleyAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_HaleyBeaten::
	lock
	faceplayer
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_HALEY_1, Route104_Text_HaleyIntro, Route104_Text_HaleyDefeat
	release
	end

Route104_EventScript_Winston::
	trainerbattle_single TRAINER_WINSTON_1, Route104_Text_WinstonIntro, Route104_Text_WinstonDefeat, Route104_EventScript_TryRegisterWinstonAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_RematchWinston
	setvar VAR_0x8004, TRAINER_WINSTON_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, Route104_EventScript_TryRegisterWinston
	msgbox Route104_Text_WinstonPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_TryRegisterWinstonAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterWinstonAfterBattle
	release
	end

Route104_EventScript_RegisterWinstonAfterBattle::
	msgbox Route104_Text_WinstonRegister2, MSGBOX_DEFAULT
	register_matchcall TRAINER_WINSTON_1
	release
	end

Route104_EventScript_TryRegisterWinston::
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterWinston
	msgbox Route104_Text_WinstonPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_RegisterWinston::
	msgbox Route104_Text_WinstonRegister1, MSGBOX_DEFAULT
	register_matchcall TRAINER_WINSTON_1
	release
	end

Route104_EventScript_RematchWinston::
	trainerbattle_rematch TRAINER_WINSTON_1, Route104_Text_WinstonRematchIntro, Route104_Text_WinstonRematchDefeat
	msgbox Route104_Text_WinstonPostRematch, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Cindy::
	goto_if_defeated TRAINER_CINDY_1, Route104_EventScript_CindyBeaten
	trainerbattle_single TRAINER_CINDY_1, Route104_Text_CindyIntro, Route104_Text_CindyDefeat, Route104_EventScript_CindyAfterBattle
	release
	end

Route104_EventScript_CindyAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route104_Text_CindyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_CindyBeaten::
	lock
	faceplayer
	msgbox Route104_Text_CindyPostBattle, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_CINDY_1, Route104_Text_CindyIntro, Route104_Text_CindyDefeat
	release
	end

Route104_EventScript_Gina::
	trainerbattle_double TRAINER_GINA_AND_MIA_1, Route104_Text_GinaIntro, Route104_Text_GinaDefeat, Route104_Text_GinaNotEnoughMons
	special GetPlayerBigGuyGirlString
	msgbox Route104_Text_GinaPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Mia::
	trainerbattle_double TRAINER_GINA_AND_MIA_1, Route104_Text_MiaIntro, Route104_Text_MiaDefeat, Route104_Text_MiaNotEnoughMons
	special GetPlayerBigGuyGirlString
	msgbox Route104_Text_MiaPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Darian::
	goto_if_defeated TRAINER_DARIAN, Route104_EventScript_DarianBeaten
	trainerbattle_single TRAINER_DARIAN, Route104_Text_DarianIntro, Route104_Text_DarianDefeat, Route104_EventScript_DarianAfterBattle
	release
	end

Route104_EventScript_DarianAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route104_Text_DarianPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_DarianBeaten::
	lock
	faceplayer
	msgbox Route104_Text_DarianPostBattle, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_DARIAN, Route104_Text_DarianIntro, Route104_Text_DarianDefeat
	release
	end

Route104_Text_BrineyLivesInSeasideCottage:
	.string "That seaside cottage is where\n"
	.string "MR. BRINEY lives.\p"
	.string "He was once a mighty sailor who never\n"
	.string "feared the sea, however stormy.$"

@ Story dialogue row 3712 (2026-12-03): the forest is still healthy before the player gets there.
Route104_Text_WhatsItLikeAtBottomOfSea:
	.string "PETALBURG WOODS is the best place\n"
	.string "in HOENN to catch bugs.\p"
	.string "The trees are so green, and the\n"
	.string "POKéMON in there are always healthy!$"

Route104_Text_ThrowBallAtWeakenedPokemon:
	.string "If you're going to throw a POKé BALL,\n"
	.string "weaken the wild POKéMON first.\p"
	.string "It will be easier to catch if it's been\n"
	.string "poisoned, burned, or lulled to sleep.$"

Route104_Text_OnlyThrowBallAtWildPokemon:
	.string "You're a thief if you try to steal\n"
	.string "someone else's POKéMON.\p"
	.string "You should throw POKé BALLS only at\n"
	.string "wild POKéMON.$"

Route104_Text_ImATreasureHunter:
	.string "Oh, no, I'm not a TRAINER.\n"
	.string "I'm a treasure hunter!\p"
	.string "Here, take my spare\n"
	.string "METAL DETECTOR.$"

Route104_Text_ReceivedMetalDetector:
	.string "{PLAYER} received the\n"
	.string "METAL DETECTOR!$"

Route104_Text_MetalDetectorWalkSlowly:
	.string "Switch it on and walk slowly.\p"
	.string "It beeps when you're right next to\n"
	.string "something buried, and it tells you\l"
	.string "which way to look.$"

Route104_Text_FoundAnyTreasure:
	.string "Found any treasure yet?$"

Route104_Text_LikeFillingMouthWithSeedsTakeThis:
	.string "I like filling my mouth with seeds,\n"
	.string "then spitting them out fast!\p"
	.string "You can have this, so you try it out!\p"
	.string "Use it on a POKéMON, and it will learn\n"
	.string "a move for firing seeds rapidly.$"

Route104_Text_TMsAreOneTimeUse:
	.string "A word of advice!\p"
	.string "A TM, TECHNICAL MACHINE, is good only\n"
	.string "for one-time use.\p"
	.string "Once you use it, it's gone.\n"
	.string "Think twice before using it!$"

Route104_Text_MrBrineysCottage:
	.string "MR. BRINEY'S COTTAGE$"

Route104_Text_RouteSignPetalburg:
	.string "ROUTE 1O4\n"
	.string "{RIGHT_ARROW} PETALBURG CITY$"

Route104_Text_RouteSignRustboro:
	.string "ROUTE 1O4\n"
	.string "{UP_ARROW} RUSTBORO CITY$"

Route104_Text_PrettyPetalFlowShop:
	.string "PRETTY PETAL FLOWER SHOP$"

Route104_Text_TrainerTipsDoubleBattles:
	.string "Until you clear this route, you can't\n"
	.string "use the {PKMN} BOX LINK, TELEPORTER\l"
	.string "or REPELS, or run away from wild\l"
	.string "POKéMON in battle.$"

Route104_Text_MayWeShouldRegister:
	.string "MAY: Oh, hi, {PLAYER}{KUN}!\p"
	.string "DEVON upgraded your POKéNAV with\n"
	.string "the MATCH CALL system, huh?\p"
	.string "We should register each other so we\n"
	.string "can get in contact anytime.$"

Route104_Text_RegisteredMay:
	.string "{PLAYER} registered MAY\n"
	.string "in the POKéNAV.$"

Route104_Text_MayHowsYourPokedex:
	.string "MAY: Oh, by the way, {PLAYER}{KUN},\n"
	.string "how's your POKéDEX coming along?$"

Route104_Text_MayMinesDecentLetsBattle:
	.string "Mine's looking pretty decent.\n"
	.string "So…\l"
	.string "How about a little battle?$"

Route104_Text_MayHaventRaisedPokemon:
	.string "MAY: Oh, what's the matter?\p"
	.string "Haven't you caught or raised your\n"
	.string "POKéMON very much?\p"
	.string "That's not very good for a TRAINER!$"

Route104_Text_MayLetsBattle:
	.string "MAY: So, what do you think?\n"
	.string "How about a little battle here?$"

Route104_Text_MayIntro:
	.string "MAY: You just became a TRAINER,\n"
	.string "{PLAYER}{KUN}. I'm not going to lose!$"

Route104_Text_MayDefeat:
	.string "Yikes!\n"
	.string "You're better than I expected!$"

Route104_Text_MayPostBattle:
	.string "MAY: I can tell you've gotten pretty\n"
	.string "good with the way you handle POKéMON.\p"
	.string "But instead of only making them\n"
	.string "battle, you should be like MR. BRINEY.\p"
	.string "It's important to become friends with\n"
	.string "POKéMON, too.$"

Route104_Text_BrendanWeShouldRegister:
	.string "BRENDAN: Oh, hey, {PLAYER}!\p"
	.string "Cool, you had DEVON install the MATCH\n"
	.string "CALL system on your POKéNAV!\p"
	.string "Let's register each other in our\n"
	.string "POKéNAVS so we can keep in touch.$"

Route104_Text_RegisteredBrendan:
	.string "{PLAYER} registered BRENDAN\n"
	.string "in the POKéNAV.$"

Route104_Text_BrendanHowsYourPokedex:
	.string "BRENDAN: {PLAYER}, how's your POKéDEX?\n"
	.string "Have you filled in any pages yet?$"

Route104_Text_BrendanDoingGreatLetsBattle:
	.string "Me, I'm doing great!\p"
	.string "Want to check out how good I am with\n"
	.string "a battle?$"

Route104_Text_BrendanNoConfidence:
	.string "BRENDAN: What's the matter? Don't have\n"
	.string "any confidence in your POKéMON?$"

Route104_Text_BrendanLetsBattle:
	.string "BRENDAN: What's up?\n"
	.string "Want to have a battle with me?$"

Route104_Text_BrendanIntro:
	.string "BRENDAN: I know you just became\n"
	.string "a TRAINER, but I won't go easy!$"

Route104_Text_BrendanDefeat:
	.string "Hmm…\n"
	.string "You're pretty good.$"

Route104_Text_BrendanPostBattle:
	.string "BRENDAN: You've gotten pretty decent\n"
	.string "at handling POKéMON.\p"
	.string "But, you know, you shouldn't just be\n"
	.string "making POKéMON battle.\p"
	.string "Like MR. BRINEY, it's important to\n"
	.string "become friends with your POKéMON.$"

@ The rival registers on ROUTE 101 now (after the 25 POKé BALLS); this only runs for older saves.
Route104_EventScript_RegisterMay::
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox Route104_Text_RegisteredMay, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	return

@ The rival registers on ROUTE 101 now (after the 25 POKé BALLS); this only runs for older saves.
Route104_EventScript_RegisterBrendan::
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox Route104_Text_RegisteredBrendan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	return

@ ---------------------------------------------------------------- DRAGON GATE (Scenes row 78, src/dragon_gate.c)
@ The gate is in sight from RUSTBORO. Walking in from there doesn't redraw what's already on screen, so the orb and
@ an open gate would only show up later. For the same reason the gate's tiles sit in the same slots (464-493) of both
@ the Rustboro and the RustboroMetro tileset: with different slots the statues vanished on crossing over.
Route104_EventScript_RedrawDragonGate::
	setvar VAR_TEMP_3, 0
	special DrawWholeMapView
	end

@ Story dialogue 3802-3803.
Route104_EventScript_DragonKeeper::
	lock
	faceplayer
	goto_if_set FLAG_DRAGON_GATE_OPEN, Route104_EventScript_DragonKeeperOpen
	msgbox Route104_Text_DragonKeeper, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_DragonKeeperOpen::
	msgbox Route104_Text_DragonKeeperOpen, MSGBOX_DEFAULT
	release
	end

@ One per pedestal; the number is the pedestal's enum MoonPhase (include/moon.h).
Route104_EventScript_MoonPedestal0::
	setvar VAR_0x8004, 0
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal1::
	setvar VAR_0x8004, 1
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal2::
	setvar VAR_0x8004, 2
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal3::
	setvar VAR_0x8004, 3
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal4::
	setvar VAR_0x8004, 4
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal5::
	setvar VAR_0x8004, 5
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal6::
	setvar VAR_0x8004, 6
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal7::
	setvar VAR_0x8004, 7
	goto Route104_EventScript_MoonPedestal
	end

Route104_EventScript_MoonPedestal::
	lockall
	goto_if_set FLAG_DRAGON_GATE_OPEN, Route104_EventScript_MoonPedestalDone
	specialvar VAR_RESULT, DragonGate_IsLockedToday
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_MoonPedestalLocked
	msgbox Route104_Text_PlaceMoonOrb, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_EventScript_MoonPedestalEnd
	closemessage
	playse SE_CLICK
	specialvar VAR_RESULT, DragonGate_PlaceOrb
	delay 40
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_OpenDragonGate
	playse SE_FAILURE
	msgbox Route104_Text_WrongPedestal, MSGBOX_DEFAULT
Route104_EventScript_MoonPedestalEnd::
	releaseall
	end

Route104_EventScript_MoonPedestalLocked::
	msgbox Route104_Text_PedestalLocked, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_MoonPedestalDone::
	msgbox Route104_Text_MoonOrbGlows, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_OpenDragonGate::
	setflag FLAG_DRAGON_GATE_OPEN
	playse SE_DOOR
	callnative DragonGate_ApplyState
	special DrawWholeMapView
	delay 40
	applymovement LOCALID_ROUTE104_DRAGON_KEEPER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route104_Text_DragonKeeperOpen, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Route104_EventScript_SunStatue::
	msgbox Route104_Text_SunStatue, MSGBOX_SIGN
	end

Route104_EventScript_StoneEarth::
	lockall
	msgbox Route104_Text_StoneEarth, MSGBOX_DEFAULT
	goto_if_ne VAR_DRAGON_GATE_ORB, 0, Route104_EventScript_StoneEarthEnd
	msgbox Route104_Text_OrbBesideEarth, MSGBOX_DEFAULT
Route104_EventScript_StoneEarthEnd::
	releaseall
	end

@ V17: the gate shows tonight's moon, so the player knows what to match.
Route104_EventScript_DragonGate::
	lockall
	msgbox Route104_Text_DragonGate, MSGBOX_DEFAULT
	callnative DragonGate_ShowMoon
	special DragonGate_BufferPhaseName
	msgbox Route104_Text_DragonGateMoon, MSGBOX_DEFAULT
	callnative DragonGate_HideMoon
	closemessage
	releaseall
	end

Route104_Text_DragonKeeper:
	.string "DRAGON KEEPER: Dragons are powerful\n"
	.string "POKéMON with a deep intuition for the\l"
	.string "sun, the moon and the stars.\p"
	.string "To meet them, you have to prove you\n"
	.string "understand these systems too.\p"
	.string "The dragons rise when the sun, the\n"
	.string "earth and the moon stand as they do\l"
	.string "tonight.$"

Route104_Text_DragonKeeperOpen:
	.string "DRAGON KEEPER: …The dragons have\n"
	.string "noticed you.\p"
	.string "Go on. They'll be waiting in the\n"
	.string "grass.$"

@ The lines below aren't in the content sheet (Claude drafts).
Route104_Text_PlaceMoonOrb:
	.string "There's a round hollow in the\n"
	.string "pedestal.\p"
	.string "Place the MOON orb here?$"

Route104_Text_WrongPedestal:
	.string "…Nothing happened. The MOON orb went\n"
	.string "dim.\p"
	.string "Try again tomorrow night.$"

Route104_Text_PedestalLocked:
	.string "The MOON orb is dim.\p"
	.string "Try again tomorrow night.$"

Route104_Text_MoonOrbGlows:
	.string "The stones are humming softly.$"

Route104_Text_SunStatue:
	.string "A statue of the SUN.$"

Route104_Text_StoneEarth:
	.string "A stone EARTH, seen from above the\n"
	.string "NORTH POLE.\p"
	.string "An arrow is carved around it. It runs\n"
	.string "counterclockwise: the path of the\l"
	.string "MOON.$"

Route104_Text_OrbBesideEarth:
	.string "A MOON orb is resting beside it.$"

Route104_Text_DragonGate:
	.string "A heavy gate with a crescent moon on\n"
	.string "it. There's no keyhole.$"

Route104_Text_DragonGateMoon:
	.string "Tonight's moon glows on the gate:\n"
	.string "{STR_VAR_1}.$"

@ Story dialogue 3863: next to the tide flats on the SOUTH beach.
Route104_EventScript_TideWatcher::
	msgbox Route104_Text_TideWatcher, MSGBOX_NPC
	end

Route104_Text_TideWatcher:
	.string "The tide here goes out twice a day and\n"
	.string "comes back in twice a day.\p"
	.string "It follows the moon, so it's about 50\n"
	.string "minutes later every day.\p"
	.string "Around a new moon or a full moon, the\n"
	.string "water goes out the farthest. Those are\l"
	.string "spring tides.\p"
	.string "Around a half moon, it doesn't go out as\n"
	.string "far. Those are neap tides.\p"
	.string "When the water's out, POKéMON come up\n"
	.string "onto the sand.\p"
	.string "I've heard there's treasure out there\n"
	.string "too, if you catch the lowest tides.$"
