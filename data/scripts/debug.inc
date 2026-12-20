Debug_MessageEnd:
	waitmessage
	waitbuttonpress
	releaseall
	end

Debug_ShowFieldMessageStringVar4::
	special ShowFieldMessageStringVar4
	goto Debug_MessageEnd

Debug_CheatStart::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_PHOTOGRAPHED_ROUTE103_WURMPLE
	setflag FLAG_DEFEATED_OLDALE_FOOTPRINTS_MAN
	setflag FLAG_BIRCH_PHOTO_QUEST_STARTED
	setflag FLAG_STEVE_CAMERA_TALK_DONE
	setvar VAR_OLDALE_TOWN_STATE, 2
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON @ V14: the red-eyed POOCHYENA (in play, its removeobject sets this)
	setflag FLAG_ADVENTURE_STARTED
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_ROUTE101_STATE, 3
	givemon SPECIES_TREECKO, 20, ITEM_NONE
	givemon SPECIES_TORCHIC, 20, ITEM_NONE
	givemon SPECIES_MUDKIP, 20, ITEM_NONE
	givemon SPECIES_WAILMER, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_DIVE, move4 = MOVE_STRENGTH
	givemon SPECIES_TROPIUS, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_ROCK_SMASH, move4 = MOVE_FLASH
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 2
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setvar VAR_LITTLEROOT_TOWN_STATE, 4 @ 4: Received Running Shoes
	setvar VAR_LITTLEROOT_INTRO_STATE, 7 @ 7: Told to go meet rival
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4 @ 4: Received Pokedex
	setflag FLAG_RECEIVED_BIKE
	additem ITEM_ACRO_BIKE
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setvar VAR_ROUTE116_STATE, 2
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	setflag FLAG_VISITED_OLDALE_TOWN
	setflag FLAG_VISITED_DEWFORD_TOWN
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_VISITED_SLATEPORT_CITY
	setflag FLAG_VISITED_MAUVILLE_CITY
	setflag FLAG_VISITED_RUSTBORO_CITY
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_VISITED_LILYCOVE_CITY
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	release
	end

Debug_CheatStartFrlg::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_PALLET_LADY_NOT_BLOCKING_SIGN
	setflag FLAG_OPENED_START_MENU
	setflag FLAG_VISITED_OAKS_LAB
	setflag FLAG_BEAT_RIVAL_IN_OAKS_LAB
	givemon SPECIES_BULBASAUR, 20, ITEM_NONE
	givemon SPECIES_CHARMANDER, 20, ITEM_NONE
	givemon SPECIES_SQUIRTLE, 20, ITEM_NONE
	givemon SPECIES_PSYDUCK, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_STRENGTH, move4 = MOVE_ROCK_SMASH
	givemon SPECIES_FARFETCHD, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_FLASH, move4 = MOVE_FURY_ATTACK
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setflag FLAG_HIDE_RIVAL_IN_LAB
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1 @ prevents Oak scene when trying to enter Route 1
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6 @ state after handing in parcel and getting pokedex
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 2
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 1
	setvar VAR_MAP_SCENE_ROUTE22, 1
	setvar VAR_MAP_SCENE_POKEMON_CENTER_TEALA, 1 @ end
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_SYS_B_DASH
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_GOT_BIKE_VOUCHER
	setflag FLAG_GOT_BICYCLE
	additem ITEM_BICYCLE
	setflag FLAG_WORLD_MAP_PALLET_TOWN
	setflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	setflag FLAG_WORLD_MAP_PEWTER_CITY
	setflag FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_CERULEAN_CITY
	setflag FLAG_WORLD_MAP_VERMILION_CITY
	setflag FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_LAVENDER_TOWN
	setflag FLAG_WORLD_MAP_CELADON_CITY
	setflag FLAG_WORLD_MAP_FUCHSIA_CITY
	setflag FLAG_WORLD_MAP_SAFFRON_CITY
	setflag FLAG_WORLD_MAP_CINNABAR_ISLAND
	setflag FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR
	setflag FLAG_WORLD_MAP_ONE_ISLAND
	setflag FLAG_WORLD_MAP_TWO_ISLAND
	setflag FLAG_WORLD_MAP_THREE_ISLAND
	setflag FLAG_WORLD_MAP_FOUR_ISLAND
	setflag FLAG_WORLD_MAP_FIVE_ISLAND
	setflag FLAG_WORLD_MAP_SIX_ISLAND
	setflag FLAG_WORLD_MAP_SEVEN_ISLAND
	release
	end

Debug_FlagsNotSetOverworldConfigMessage::
	message Debug_FlagsNotSetOverworldConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetOverworldConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/overworld.h'!$"

Debug_FlagsNotSetBattleConfigMessage::
	message Debug_FlagsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/battle.h'!$"

Debug_VarsNotSetBattleConfigMessage::
	message Debug_VarsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_VarsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable var in:\l"
	.string "'include/config/battle.h'!$"

Debug_BoxFilledMessage::
	message Debug_BoxFilledMessage_Text
	goto Debug_MessageEnd

Debug_BoxFilledMessage_Text:
	.string "Storage boxes filled!$"

Debug_EventScript_CheckEVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckEVs_End
	callnative Script_GetChosenMonOffensiveEVs
	msgbox Debug_EventScript_Text_OffensiveEVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveEVs
	msgbox Debug_EventScript_Text_DefensiveEVs, MSGBOX_DEFAULT
Debug_EventScript_CheckEVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveEVs:
	.string "ATK EVs: {STR_VAR_1}, SPATK EVs: {STR_VAR_2}, SPEED EVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveEVs:
	.string "HP EVs: {STR_VAR_1}, DEF EVs: {STR_VAR_2}, SPDEF EVs: {STR_VAR_3}$"

Debug_EventScript_CheckIVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckIVs_End
	callnative Script_GetChosenMonOffensiveIVs
	msgbox Debug_EventScript_Text_OffensiveIVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveIVs
	msgbox Debug_EventScript_Text_DefensiveIVs, MSGBOX_DEFAULT
Debug_EventScript_CheckIVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveIVs:
	.string "ATK IVs: {STR_VAR_1}, SPATK IVs: {STR_VAR_2}, SPEED IVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveIVs:
	.string "HP IVs: {STR_VAR_1}, DEF IVs: {STR_VAR_2}, SPDEF IVs: {STR_VAR_3}$"

Debug_EventScript_Script_1::
	release
	end

Debug_EventScript_Script_2::
	release
	end

Debug_EventScript_Script_3::
	release
	end

Debug_EventScript_Script_4::
	release
	end

Debug_EventScript_Script_5::
	release
	end

Debug_EventScript_Script_6::
	release
	end

Debug_EventScript_Script_7::
	release
	end

Debug_EventScript_Script_8::
	release
	end

Debug_CheckSaveBlock::
	callnative CheckSaveBlock1Size
	msgbox Debug_SaveBlock1Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock2Size
	msgbox Debug_SaveBlock2Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock3Size
	msgbox Debug_SaveBlock3Size, MSGBOX_DEFAULT
	callnative CheckPokemonStorageSize
	msgbox Debug_PokemonStorageSize, MSGBOX_DEFAULT
	release
	end

Debug_SaveBlock1Size::
	.string "SaveBlock1 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock2Size::
	.string "SaveBlock2 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock3Size::
	.string "SaveBlock3 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_PokemonStorageSize::
	.string "{PKMN}Storage size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_CheckROMSpace::
	callnative CheckROMSize
	msgbox Debug_ROMSize, MSGBOX_DEFAULT
	release
	end

Debug_ROMSize::
	.string "ROM size: {STR_VAR_1}MB/32MB.\n"
	.string "Free space: {STR_VAR_2}MB.$"

Debug_HatchAnEgg::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_HatchAnEgg_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_ne VAR_RESULT, SPECIES_EGG, DebugScript_HatchAnEgg_CantForceHatch
	special EggHatch
Debug_HatchAnEgg_End::
	releaseall
	end

Debug_NoPokemon::
	msgbox DebugScript_Text_EmptyParty, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_HatchAnEgg_CantForceHatch::
	msgbox DebugScript_HatchAnEgg_Text_NotAnEgg, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_Text_EmptyParty::
	.string "You have no Pokémon nor Eggs.$"

DebugScript_HatchAnEgg_Text_NotAnEgg::
	.string "That's not a Pokémon Egg.$"

DebugScript_ZeroDaycareMons::
	msgbox DebugText_DaycareNoPokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_OneDaycareMons::
	msgbox DebugText_DaycareOnePokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_DaycareMonsNotCompatible::
	msgbox DebugText_DaycarePokemonNotCompatible, MSGBOX_DEFAULT
	releaseall
	end

DebugText_DaycareNoPokemon:
	.string "You have no Pokémon at Daycare.$"

DebugText_DaycareOnePokemon:
	.string "You have only one Pokémon at Daycare.$"

DebugText_DaycarePokemonNotCompatible:
	.string "Your Pokémon at Daycare can't\nhave babies together!$"

Debug_ShowExpansionVersion::
	callnative BufferExpansionVersion
	msgbox Debug_ExpansionVersion, MSGBOX_DEFAULT
	release
	end

Debug_ExpansionVersion:
	.string "pokeemerald-expansion {STR_VAR_1}$"

Debug_Follower_NPC_Not_Enabled::
	msgbox Debug_Enable_To_Use_Follower_NPCs, MSGBOX_DEFAULT
	release
	end

Debug_Enable_To_Use_Follower_NPCs:
	.string "Feature unavailable.\nSet FNPC_ENABLE_NPC_FOLLOWERS to\lTRUE in 'include/config/follower_npc.h'.$"

Debug_Follower_NPC_Event_Script::
	lock
	facefollowernpc
	msgbox Debug_Follower_NPC_Test_Message, MSGBOX_DEFAULT
	releaseall
	end

Debug_Follower_NPC_Test_Message:
	.string "This is a Follower NPC test.$"

Debug_EventScript_Steven_Multi::
	call MossdeepCity_SpaceCenter_2F_EventScript_ChoosePartyForMultiBattle
	release
	end

@ Starter regions: reset the starter choice and re-open Birch's bag (no battle, no Pokémon given).
Debug_EventScript_ChooseStarterAgain::
	callnative Debug_ChooseStarterAgain, waitstate=1
	msgbox Debug_Text_StarterChoice, MSGBOX_DEFAULT
	release
	end

Debug_Text_StarterChoice:
	.string "{STR_VAR_1}: you chose {STR_VAR_2}.\n"
	.string "Your rival gets {STR_VAR_3}.$"

@ Red-eyed aura prototype: wild Lv 25 Mewtwo with the red-eyed bit set.
Debug_EventScript_RedEyedMewtwo::
	setwildbattle SPECIES_MEWTWO, 25
	callnative RedEyed_SetWildLeadRedEyed
	dowildbattle
	release
	end

Debug_EventScript_WallyTutorial::
	special SavePlayerParty
	special LoadWallyZigzagoon
	special StartWallyTutorialBattle
	special LoadPlayerParty
	release
	end

Debug_BerryPestsDisabled::
	msgbox DebugText_BerryPestsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryPestsDisabled:
	.string "OW_BERRY_PESTS is disabled.\n"
	.string "Unable to force pests onto berry trees.$"

Debug_BerryWeedsDisabled::
	msgbox DebugText_BerryWeedsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryWeedsDisabled:
	.string "OW_BERRY_WEEDS is disabled.\n"
	.string "Unable to force weeds onto berry trees.$"

Debug_EventScript_InflictStatus1::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single
	case 1, Debug_EventScript_InflictStatus1_Party
	case 2, Debug_EventScript_InflictStatus1_Close
Debug_EventScript_InflictStatus1_Close:
	releaseall
	end

Debug_EventScript_InflictStatus1_Single:
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single_Poison
	case 1, Debug_EventScript_InflictStatus1_Single_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Single_Sleep
	case 3, Debug_EventScript_InflictStatus1_Single_Burn
	case 4, Debug_EventScript_InflictStatus1_Single_Freeze
	case 5, Debug_EventScript_InflictStatus1_Single_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_KoPokemon::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	setko VAR_0x8004
	releaseall
	end

Debug_EventScript_SetHiddenNature::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_ChangeNature_Text_Hardy, 0
	dynmultipush Debug_EventScript_ChangeNature_Text_Lonely, 1
	dynmultipush Debug_EventScript_ChangeNature_Text_Brave, 2
	dynmultipush Debug_EventScript_ChangeNature_Text_Adamant, 3
	dynmultipush Debug_EventScript_ChangeNature_Text_Naughty, 4
	dynmultipush Debug_EventScript_ChangeNature_Text_Bold, 5
	dynmultipush Debug_EventScript_ChangeNature_Text_Docile, 6
	dynmultipush Debug_EventScript_ChangeNature_Text_Relaxed, 7
	dynmultipush Debug_EventScript_ChangeNature_Text_Impish, 8
	dynmultipush Debug_EventScript_ChangeNature_Text_Lax, 9
	dynmultipush Debug_EventScript_ChangeNature_Text_Timid, 10
	dynmultipush Debug_EventScript_ChangeNature_Text_Hasty, 11
	dynmultipush Debug_EventScript_ChangeNature_Text_Serious, 12
	dynmultipush Debug_EventScript_ChangeNature_Text_Jolly, 13
	dynmultipush Debug_EventScript_ChangeNature_Text_Naive, 14
	dynmultipush Debug_EventScript_ChangeNature_Text_Modest, 15
	dynmultipush Debug_EventScript_ChangeNature_Text_Mild, 16
	dynmultipush Debug_EventScript_ChangeNature_Text_Quiet, 17
	dynmultipush Debug_EventScript_ChangeNature_Text_Bashful, 18
	dynmultipush Debug_EventScript_ChangeNature_Text_Rash, 19
	dynmultipush Debug_EventScript_ChangeNature_Text_Calm, 20
	dynmultipush Debug_EventScript_ChangeNature_Text_Gentle, 21
	dynmultipush Debug_EventScript_ChangeNature_Text_Sassy, 22
	dynmultipush Debug_EventScript_ChangeNature_Text_Careful, 23
	dynmultipush Debug_EventScript_ChangeNature_Text_Quirky, 24
	dynmultistack 0, 0, TRUE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	special SetHiddenNature
	releaseall
	end

Debug_EventScript_SetAbility::
	special ChoosePartyMon
	callnative DebugNative_GetAbilityNames
	dynmultipush gStringVar1, 0
	dynmultipush gStringVar2, 1
	dynmultipush gStringVar3, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_SetAbilityClose
	special SetAbility
Debug_EventScript_SetAbilityClose:
	releaseall
	end

Debug_EventScript_SetFriendship::
	special ChoosePartyMon
	callnative DebugNative_Party_SetFriendship
	releaseall
	end

Debug_EventScript_GivePokerus::
	special ChoosePartyMon
	callnative DebugNative_Party_SetPokerus
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Poison:
	setstatus1 STATUS1_POISON, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Paralysis:
	setstatus1 STATUS1_PARALYSIS, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Sleep:
	setstatus1 STATUS1_SLEEP, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Burn:
	setstatus1 STATUS1_BURN, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Freeze:
	setstatus1 STATUS1_FREEZE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Frostbite:
	setstatus1 STATUS1_FROSTBITE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Party:
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Party_Poison
	case 1, Debug_EventScript_InflictStatus1_Party_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Party_Sleep
	case 3, Debug_EventScript_InflictStatus1_Party_Burn
	case 4, Debug_EventScript_InflictStatus1_Party_Freeze
	case 5, Debug_EventScript_InflictStatus1_Party_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Poison:
	setstatus1 STATUS1_POISON, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Paralysis:
	setstatus1 STATUS1_PARALYSIS, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Sleep:
	setstatus1 STATUS1_SLEEP, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Burn:
	setstatus1 STATUS1_BURN, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Freeze:
	setstatus1 STATUS1_FREEZE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Frostbite:
	setstatus1 STATUS1_FROSTBITE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Text_Single:
	.string "Single$"

Debug_EventScript_InflictStatus1_Text_PartyWide:
	.string "Party-wide$"

Debug_EventScript_InflictStatus1_Text_Close:
	.string "Close$"

Debug_EventScript_InflictStatus1_Text_Poison:
	.string "Poison$"

Debug_EventScript_InflictStatus1_Text_Paralysis:
	.string "Paralysis$"

Debug_EventScript_InflictStatus1_Text_Sleep:
	.string "Sleep$"

Debug_EventScript_InflictStatus1_Text_Burn:
	.string "Burn$"

Debug_EventScript_InflictStatus1_Text_Freeze:
	.string "Freeze$"

Debug_EventScript_InflictStatus1_Text_Frostbite:
	.string "Frostbite$"

Debug_EventScript_InflictStatus1_Text_KO:
	.string "KO$"

Debug_EventScript_ChangeNature_Text_Hardy:
	.string "Plain$"
Debug_EventScript_ChangeNature_Text_Lonely:
	.string "Reckless$"
Debug_EventScript_ChangeNature_Text_Brave:
	.string "Hulking$"
Debug_EventScript_ChangeNature_Text_Adamant:
	.string "Brawny$"
Debug_EventScript_ChangeNature_Text_Naughty:
	.string "Rowdy$"
Debug_EventScript_ChangeNature_Text_Bold:
	.string "Stout$"
Debug_EventScript_ChangeNature_Text_Docile:
	.string "Even$"
Debug_EventScript_ChangeNature_Text_Relaxed:
	.string "Stoic$"
Debug_EventScript_ChangeNature_Text_Impish:
	.string "Guarded$"
Debug_EventScript_ChangeNature_Text_Lax:
	.string "Armored$"
Debug_EventScript_ChangeNature_Text_Timid:
	.string "Skittish$"
Debug_EventScript_ChangeNature_Text_Hasty:
	.string "Daring$"
Debug_EventScript_ChangeNature_Text_Serious:
	.string "Steady$"
Debug_EventScript_ChangeNature_Text_Jolly:
	.string "Sprightly$"
Debug_EventScript_ChangeNature_Text_Naive:
	.string "Restless$"
Debug_EventScript_ChangeNature_Text_Modest:
	.string "Bookish$"
Debug_EventScript_ChangeNature_Text_Mild:
	.string "Dreamy$"
Debug_EventScript_ChangeNature_Text_Quiet:
	.string "Pensive$"
Debug_EventScript_ChangeNature_Text_Bashful:
	.string "Average$"
Debug_EventScript_ChangeNature_Text_Rash:
	.string "Fiery$"
Debug_EventScript_ChangeNature_Text_Calm:
	.string "Serene$"
Debug_EventScript_ChangeNature_Text_Gentle:
	.string "Tender$"
Debug_EventScript_ChangeNature_Text_Sassy:
	.string "Patient$"
Debug_EventScript_ChangeNature_Text_Careful:
	.string "Wary$"
Debug_EventScript_ChangeNature_Text_Quirky:
	.string "Mellow$"

Debug_EventScript_EWRAMCounters::
	callnative CheckEWRAMCounters
	msgbox Debug_EventScript_EWRAMCounters_Text, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_EWRAMCounters_Text::
	.string "Follower Steps: {STR_VAR_1}.\n"
	.string "Fishing Chain: {STR_VAR_2}.$"

Debug_EventScript_FontTest_Text_1::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel Adept Blind Bodice Clique\n"
	.string "Coast Dunce Docile Enact Eosin\l"
	.string "Furlong Focal Gnome Gondola Human\l"
	.string "Hoist Inlet Iodine Justin Jocose\l"
	.string "Knoll Koala Linden Loads Milliner\l"
	.string "Modal Number Nodule Onset Oddball\l"
	.string "Pneumo Poncho Quanta Qophs Rhone\l"
	.string "Roman Snout Sodium Tundra Tocsin\l"
	.string "Uncle Udder Vulcan Vocal Whale\l"
	.string "Woman Xmas Xenon Yunnan Young\l"
	.string "Zloty Zodiac.$"

Debug_EventScript_FontTest_Text_2::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel angel adept for the nuance loads\n"
	.string "of the arena cocoa and quaalude. Blind\l"
	.string "blind bodice for the submit oboe of the\l"
	.string "club snob and abbot. Clique clique\l"
	.string "coast for the pouch loco of the franc\l"
	.string "assoc and accede. Dunce dunce docile\l"
	.string "for the loudness mastodon of the\l"
	.string "loud statehood and huddle.$"

Debug_EventScript_FontTest_Text_3::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Enact enact eosin for the quench coed\n"
	.string "of the pique canoe and bleep. Furlong\l"
	.string "furlong focal for the genuflect\l"
	.string "profound of the motif aloof and offers.\l"
	.string "Gnome gnome gondola for the impugn\l"
	.string "logos of the unplug analog and smuggle.\l"
	.string "Human human hoist for the buddhist\l"
	.string "alcohol of the riyadh caliph and\l"
	.string "bathhouse.$"

Debug_EventScript_FontTest_Text_4::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Inlet inlet iodine for the quince\n"
	.string "champion of the ennui scampi and shiite.\l"
	.string "Justin justin jocose for the djibouti\l"
	.string "sojourn of the oranj raj and hajjis.\l"
	.string "Knoll knoll koala for the banknote\l"
	.string "lookout of the dybbuk outlook and\l"
	.string "trekked. Linden linden loads for the\l"
	.string "ulna monolog of the consul menthol and\l"
	.string "shallot.$"

Debug_EventScript_FontTest_Text_5::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Milliner milliner modal for the alumna\n"
	.string "solomon of the album custom and summon.\l"
	.string "Number number nodule for the unmade\l"
	.string "economic of the shotgun bison and\l"
	.string "tunnel. Onset onset oddball for the\l"
	.string "abandon podium of the antiquo tempo\l"
	.string "and moonlit. Pneumo pneumo poncho for\l"
	.string "the dauphin opossum of the holdup\l"
	.string "bishop and supplies.$"

Debug_EventScript_FontTest_Text_6::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Quanta quanta qophs for the inquest\n"
	.string "sheqel of the cinq coq and suqqu. Rhone\l"
	.string "rhone roman for the burnt porous of the\l"
	.string "lemur clamor and carrot. Snout snout\l"
	.string "sodium for the ensnare bosom of the\l"
	.string "genus pathos and missing. Tundra\l"
	.string "tundra tocsin for the nutmeg isotope\l"
	.string "of the peasant ingot and ottoman.$"

Debug_EventScript_FontTest_Text_7::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Uncle uncle udder for the dunes cloud\n"
	.string "of the hindu thou and continuum. Vulcan\l"
	.string "vulcan vocal for the alluvial ovoid of\l"
	.string "the yugoslav chekhov and revved. Whale\l"
	.string "whale woman for the meanwhile blowout\l"
	.string "of the forepaw meadow and glowworm.\l"
	.string "Xmas xmas xenon for the bauxite\l"
	.string "doxology of the tableaux equinox and\l"
	.string "exxon.$"

Debug_EventScript_FontTest_Text_8::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Yunnan yunnan young for the dynamo\n"
	.string "coyote of the obloquy employ and\l"
	.string "sayyid. Zloty zloty zodiac for the gizmo\l"
	.string "ozone of the franz laissez and buzzing.$"


Debug_EventScript_FontTest_Text_9::                 @ Special thanks to Nintendo for this nice pangram to test other glyphs
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "42 × 138 = 5796.\n"
	.string "Mr Jock, TV quiz PhD: bags 20% fewer\l"
	.string "lynx at a café; voilà, they're “worth”\l"
	.string "♂1/♀1 = ¥1. That's 10 + 9 - 8 = 11\l"
	.string "Nintendo GBA can connect to a Nintendo\l"
	.string "GameCube console! He claimed-though I don't\l"
	.string "believe him-to have done so in an eyes-shut\l"
	.string "state…?$"

Debug_PrintFontTest::
	msgbox Debug_EventScript_FontTest_Text_1, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_2, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_3, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_4, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_5, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_6, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_7, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_8, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_9, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FontTest::
	lockall
	goto Debug_PrintFontTest
@	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
@	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
@	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
@	switch VAR_RESULT
@	case 0, Debug_EventScript_InflictStatus1_Single
@	case 1, Debug_EventScript_InflictStatus1_Party
@	case 2, Debug_EventScript_InflictStatus1_Close
@Debug_EventScript_InflictStatus1_Close:
@	releaseall
@	end

Debug_EventScript_TellTheTime::
	callnative DebugMenu_CalculateTime
	msgbox Debug_EventScript_TellTheTime_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_PrintTimeOfDay::
	callnative DebugMenu_CalculateTimeOfDay
	msgbox DebugEventScript_PrintWeekday_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled::
	msgbox Debug_EventScript_FakeRTCNotEnabled_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled_Text_0:
	.string "You currently do not have Fake RTC\nenabled. Please enable it in include/\lconfig/overworld.h$"


Debug_EventScript_TellTheTime_Text_0:
	.string "Time and date:\n"
	.string "{STR_VAR_1}, {STR_VAR_2}:{STR_VAR_3}$"

DebugEventScript_PrintWeekday_Text_0:
	.string "Time of day: {STR_VAR_1}$"

@ ---------------------------------------------------------------------------------------------
@ Opening test starts (Utilities > Start at opening…). Use on a new game. Each start sets
@ everything the earlier opening scenes would have set, gives the party (06 to 10: MUDKIP lvl 8;
@ 12 and later: MUDKIP lvl 10 + HOOTHOOT lvl 10), then warps to where the scene starts. Each Debug_Opening_After* sets the state right
@ after that scene and calls the one before it.
Debug_Opening_AfterIntro:
	call PlayersHouse_EventScript_SetFamilyFlags
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Debug_Opening_SetRespawnMale
	call_if_eq VAR_RESULT, FEMALE, Debug_Opening_SetRespawnFemale
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setflag FLAG_SET_WALL_CLOCK
	setflag FLAG_SEEN_BILL_TV_SPECIAL
	setflag FLAG_SYS_TV_HOME
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_TOWN_STATE, 2
	return

Debug_Opening_AfterLabTalk:
	call Debug_Opening_AfterIntro
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON @ V14: the red-eyed POOCHYENA (in play, its removeobject sets this)
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_STARTER_REGION, 0 @ Hoenn
	setvar VAR_STARTER_MON, 2 @ Water slot: MUDKIP (the party itself comes from Debug_Opening_GiveParty*)
	additem ITEM_ULTRA_BALL, 2
	setflag FLAG_OPENING_ERRAND_STARTED
	clearflag FLAG_HIDE_ROUTE_101_BOY
	setvar VAR_BIRCH_LAB_STATE, 3
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	return

Debug_Opening_AfterSteve:
	call Debug_Opening_AfterLabTalk
	setflag FLAG_VISITED_OLDALE_TOWN
	removeitem ITEM_ULTRA_BALL, 2
	additem ITEM_PACKAGE
	setflag FLAG_RECEIVED_PACKAGE_FROM_STEVE
	return

Debug_Opening_AfterLabReturn:
	call Debug_Opening_AfterSteve
	removeitem ITEM_PACKAGE
	additem ITEM_CAMERA
	setflag FLAG_RECEIVED_CAMERA
	clearflag FLAG_HIDE_ROUTE_103_RED_EYED_WURMPLE
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_ENABLE_PROF_BIRCH_MATCH_CALL
	setflag FLAG_RECEIVED_NOTEBOOK
	special Notebook_BackfillNatures
	setvar VAR_REGISTER_BIRCH_STATE, 2
	setvar VAR_BIRCH_LAB_STATE, 5
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	setvar VAR_LITTLEROOT_TOWN_STATE, 3
	return

Debug_Opening_AfterSendoff:
	call Debug_Opening_AfterLabReturn
	additem ITEM_TELEPORT
	additem ITEM_POKEMON_BOX_LINK
	additem ITEM_MACH_BIKE
	additem ITEM_ACRO_BIKE
	additem ITEM_INFINITE_REPEL
	setflag FLAG_DAD_SENDOFF_DONE
	setflag FLAG_SYS_B_DASH
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setvar VAR_ROUTE101_STATE, 4
	return

Debug_Opening_AfterRival:
	call Debug_Opening_AfterSendoff
	additem ITEM_POKE_BALL, 25
	setflag FLAG_DEFEATED_RIVAL_LITTLEROOT
	setflag FLAG_DEFEATED_RIVAL_ROUTE103
	setvar VAR_ROUTE101_STATE, 5
	return

@ Debug party (Chase 2026-12-03). Given first, so the NOTEBOOK backfill sees it.
Debug_Opening_GivePartyEarly:
	givemon SPECIES_MUDKIP, 8
	return

Debug_Opening_GivePartyLate:
	givemon SPECIES_MUDKIP, 10
	givemon SPECIES_HOOTHOOT, 10
	return

@ OPENING_10 won: the red-eyed WURMPLE photographed and beaten, NOTEBOOK clue, BIRCH's call (OPENING_11) done.
Debug_Opening_AfterWurmple:
	call Debug_Opening_AfterRival
	setvar VAR_0x8004, SPECIES_WURMPLE
	setvar VAR_0x8005, 1 @ PHOTO_GRADE_PHOTOGRAPHED
	callnative Debug_SetPhotoGradeNative
	setflag FLAG_PHOTOGRAPHED_ROUTE103_WURMPLE
	setflag FLAG_HIDE_ROUTE_103_RED_EYED_WURMPLE
	setflag FLAG_CLUE_RED_EYED_UNCATCHABLE
	setflag FLAG_BIRCH_PHOTO_QUEST_STARTED
	setrespawn HEAL_LOCATION_OLDALE_TOWN
	return

@ OPENING_12 done: ARTIST VINNY beaten, STEVE's CAMERA talk done and STEVE in the POKéNAV.
Debug_Opening_AfterSteveTalk:
	call Debug_Opening_AfterWurmple
	settrainerflag TRAINER_OLDALE_FOOTPRINTS_MAN
	setflag FLAG_DEFEATED_OLDALE_FOOTPRINTS_MAN
	setflag FLAG_STEVE_CAMERA_TALK_DONE
	setflag FLAG_ENABLE_STEVE_MATCH_CALL
	setvar VAR_OLDALE_TOWN_STATE, 2
	@ Optional key items the normal route offers by now (OLDALE berry house, ROUTE 103 fisherman), so every later
	@ debug start (SCOTT, WOODS) has them too.
	additem ITEM_BERRY_POUCH
	setflag FLAG_RECEIVED_BERRY_POUCH
	additem ITEM_SUPER_ROD
	setflag FLAG_RECEIVED_SUPER_ROD
	return

@ PETALBURG_01 + PETALBURG_05 done (lore 2026-12-11): the GYM's DEVON CORP employee heard, WALLY beaten in his
@ house, treasure ZIGZAGOON received from the RESEARCH AIDE (west exit open). No EXP EXTRACTOR: it isn't in the
@ normal route until the RUSTBORO PR (debug menu: Utilities > Give EXP EXTRACTOR).
Debug_Petalburg_AfterWally:
	call Debug_Opening_AfterSteveTalk
	call Debug_Route102Trainers
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_HEARD_ROXANNE_IN_RUSTBORO
	settrainerflag TRAINER_WALLY_PETALBURG
	setflag FLAG_HIDE_PETALBURG_GYM_WALLY
	setvar VAR_PETALBURG_GYM_STATE, 2
	setvar VAR_PETALBURG_CITY_STATE, 3
	special GiveTreasureZigzagoon @ Core #66: straight into the COMPANION slot
	setflag FLAG_RECEIVED_TREASURE_ZIGZAGOON
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	return

@ PETALBURG_04: the 5 species SCOTT asks for photographed (WURMPLE is set by the opening).
Debug_Petalburg_FivePhotos:
	setvar VAR_0x8005, 1 @ PHOTO_GRADE_PHOTOGRAPHED
	setvar VAR_0x8004, SPECIES_POOCHYENA
	callnative Debug_SetPhotoGradeNative
	setvar VAR_0x8004, SPECIES_ZIGZAGOON
	callnative Debug_SetPhotoGradeNative
	setvar VAR_0x8004, SPECIES_WINGULL
	callnative Debug_SetPhotoGradeNative
	setvar VAR_0x8004, SPECIES_TAILLOW
	callnative Debug_SetPhotoGradeNative
	return

@ PETALBURG_04 done: SCOTT gave the EXP. SHARE (PARTY mode) and left; then ROUTE 104 South's METAL DETECTOR.
Debug_Petalburg_AfterScott:
	call Debug_Petalburg_AfterWally
	call Debug_Petalburg_FivePhotos
	additem ITEM_EXP_SHARE
	setflag FLAG_RECEIVED_EXP_SHARE
	setvar VAR_EXP_SHARE_MODE, EXP_SHARE_MODE_PARTY
	setvar VAR_SCOTT_STATE, 1
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	additem ITEM_DOWSING_MACHINE
	setflag FLAG_RECEIVED_METAL_DETECTOR
	call Debug_Petalburg_RattataDone
	@ ROUTE 104 South, walked through on the way to the WOODS.
	settrainerflag TRAINER_CINDY_1
	settrainerflag TRAINER_BILLY
	settrainerflag TRAINER_DARIAN
	return

@ V13: every start from the WOODS on counts as past PETALBURG_03, so QUEST_BIRCH_PHOTOS has the RATTATA (1/3):
@ photographed, beaten (sprite gone), NOTEBOOK clue; BIRCH's call is skipped.
Debug_Petalburg_RattataDone:
	setvar VAR_0x8004, SPECIES_RATTATA
	setvar VAR_0x8005, 1 @ PHOTO_GRADE_PHOTOGRAPHED
	callnative Debug_SetPhotoGradeNative
	setflag FLAG_PHOTOGRAPHED_PETALBURG_RATTATA
	setflag FLAG_HIDE_PETALBURG_RED_EYED_RATTATA
	setflag FLAG_CLUE_PETALBURG_RATTATA
	return

@ V13: ROUTE 102 lies between OLDALE and PETALBURG, so every start from PETALBURG on has its trainers beaten.
Debug_Route102Trainers:
	settrainerflag TRAINER_CALVIN_1
	settrainerflag TRAINER_RICK
	settrainerflag TRAINER_TIANA
	settrainerflag TRAINER_ALLEN
	return

@ OPENING_04: Littleroot, just below the exit. Walk north into Route 101.
Debug_EventScript_Opening04::
	call Debug_Opening_AfterIntro
	warp MAP_LITTLEROOT_TOWN, 11, 3
	waitstate
	end

@ OPENING_06: inside Oldale House 1. Talk to STEVE.
Debug_EventScript_Opening06::
	call Debug_Opening_GivePartyEarly
	call Debug_Opening_AfterLabTalk
	warp MAP_OLDALE_TOWN_HOUSE1, 0
	waitstate
	end

@ OPENING_07: in Birch's lab, below Birch. Talk to him.
Debug_EventScript_Opening07::
	call Debug_Opening_GivePartyEarly
	call Debug_Opening_AfterSteve
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	end

@ OPENING_08: outside the lab door. Walk to the town exit.
Debug_EventScript_Opening08::
	call Debug_Opening_GivePartyEarly
	call Debug_Opening_AfterLabReturn
	warp MAP_LITTLEROOT_TOWN, 2
	waitstate
	end

@ OPENING_09: Littleroot, just below the exit, after Dad's send-off. Walk north onto Route 101.
Debug_EventScript_Opening09::
	call Debug_Opening_GivePartyEarly
	call Debug_Opening_AfterSendoff
	warp MAP_LITTLEROOT_TOWN, 11, 3
	waitstate
	end

@ OPENING_10: Route 103, just below the red-eyed WURMPLE.
Debug_EventScript_Opening10::
	call Debug_Opening_GivePartyEarly
	call Debug_Opening_AfterRival
	warp MAP_ROUTE103, 10, 4
	waitstate
	end

@ OPENING_10 won -> OPENING_12: Oldale, east of ARTIST VINNY at the west exit. Talk to him (or walk to the exit);
@ after the battle STEVE comes out of his house.
Debug_EventScript_Opening12::
	call Debug_Opening_GivePartyLate
	call Debug_Opening_AfterWurmple
	warp MAP_OLDALE_TOWN, 3, 10
	waitstate
	end

@ PETALBURG arrival: east edge of PETALBURG CITY (RATTATA by the POKéMON CENTER, GYM, SCOTT, west exit still shut).
Debug_EventScript_PetalburgArrive::
	call Debug_Opening_GivePartyLate
	call Debug_Opening_AfterSteveTalk
	call Debug_Route102Trainers
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	warp MAP_PETALBURG_CITY, 28, 17
	waitstate
	end

@ PETALBURG_01 rework 2: just below WALLY's house door. Walk in for the WALLY battle; the GYM (DEVON CORP employee)
@ and the RESEARCH AIDE at the west exit are a short walk away.
Debug_EventScript_PetalburgGym::
	call Debug_Opening_GivePartyLate
	call Debug_Opening_AfterSteveTalk
	call Debug_Route102Trainers
	setflag FLAG_VISITED_PETALBURG_CITY
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	warp MAP_PETALBURG_CITY, 7, 6
	waitstate
	end

@ After PETALBURG (DEVON employee heard, WALLY beaten, treasure ZIGZAGOON received): below the GYM door; the west
@ exit to ROUTE 104 is open.
Debug_EventScript_PetalburgAfterWally::
	call Debug_Opening_GivePartyLate
	call Debug_Petalburg_AfterWally
	warp MAP_PETALBURG_CITY, 15, 9
	waitstate
	end

@ PETALBURG_04: as above, plus 5 species photographed (WURMPLE, POOCHYENA, ZIGZAGOON, WINGULL, TAILLOW),
@ standing in front of SCOTT. Talk to him for the EXP. SHARE.
Debug_EventScript_PetalburgScott::
	call Debug_Opening_GivePartyLate
	call Debug_Petalburg_AfterWally
	call Debug_Petalburg_FivePhotos
	warp MAP_PETALBURG_CITY, 13, 13
	waitstate
	end

@ PETALBURG_WOODS_02-05: after WALLY, with a SLAKOTH (lvl 8) for the statue, at the WOODS' south-west entrance.
Debug_EventScript_PetalburgWoods::
	call Debug_Opening_GivePartyLate
	givemon SPECIES_SLAKOTH, 8
	call Debug_Petalburg_AfterScott
	warp MAP_PETALBURG_WOODS, 16, 37
	waitstate
	end

@ As above, but the SLAKOTH is already donated and the red-eyed BRELOOM photographed and beaten: the log is gone.
@ Standing in the plaza by the ROUTE 104 North exit, 3 steps below the MAGMA GRUNT scene (walk up).
Debug_EventScript_PetalburgWoodsGrunt::
	call Debug_Opening_GivePartyLate
	call Debug_Petalburg_AfterScott
	setflag FLAG_PETALBURG_WOODS_SLAKOTH_GIVEN
	setflag FLAG_PHOTOGRAPHED_PETALBURG_WOODS_BRELOOM
	setflag FLAG_HIDE_PETALBURG_WOODS_BRELOOM
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, 1 @ PHOTO_GRADE_PHOTOGRAPHED
	callnative Debug_SetPhotoGradeNative
	setflag FLAG_SEEN_WOODS_FROZEN_TIME_TEXT
	settrainerflag TRAINER_JAMES_1
	warp MAP_PETALBURG_WOODS, 15, 12
	waitstate
	end

@ ROUTE 104 cleared: by the DRAGON GATE on ROUTE 104 North, just below the RUSTBORO CITY edge. Party: TORCHIC, RALTS, MACHOP, ELECTRIKE, BAGON, KRABBY, all Lv. 15; every key item so far
@ (EXP. SHARE, COMPANION ZIGZAGOON, METAL DETECTOR, WAILMER PAIL, BERRY POUCH, SUPER ROD).
@ WOODS arc done (SLAKOTH offered, BRELOOM photographed and beaten, MAGMA GRUNT beaten, MEWTWO seen, all 4 clues),
@ ROUTE 104 and WOODS trainers beaten. The CELEBI statue is NOT solved.
Debug_EventScript_Route104Cleared::
	call Debug_Route104ClearedState
	warp MAP_ROUTE104, 23, 4
	waitstate
	end

@ Scenes row 78: tonight's phase, then open the DRAGON GATE, or lock it again with the orb back by the EARTH.
@ Re-enter ROUTE 104 if you're standing on it.
Debug_EventScript_ShowTide::
	lockall
	specialvar VAR_RESULT, Tides_BufferDebugInfo
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_ShowTideForced
	msgbox Debug_Text_ShowTide, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_ShowTideForced::
	msgbox Debug_Text_ShowTideForced, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_ShowTide:
	.string "Extra sand rows: {STR_VAR_1}\n"
	.string "Strength: {STR_VAR_3}%\p"
	.string "Next high tide in {STR_VAR_2}.$"

Debug_Text_ShowTideForced:
	.string "Extra sand rows: {STR_VAR_1} (forced)\n"
	.string "Strength today: {STR_VAR_3}%\p"
	.string "Next real high tide in {STR_VAR_2}.$"

Debug_EventScript_DragonGate::
	lockall
	special DragonGate_BufferPhaseName
	goto_if_set FLAG_DRAGON_GATE_OPEN, Debug_EventScript_DragonGateLock
	msgbox Debug_Text_DragonGateOpen, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Debug_EventScript_DragonGateEnd
	setflag FLAG_DRAGON_GATE_OPEN
	goto Debug_EventScript_DragonGateEnd

Debug_EventScript_DragonGateLock::
	msgbox Debug_Text_DragonGateLock, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Debug_EventScript_DragonGateEnd
	clearflag FLAG_DRAGON_GATE_OPEN
	setvar VAR_DRAGON_GATE_ORB, 0
Debug_EventScript_DragonGateEnd::
	setvar VAR_DRAGON_GATE_LOCK_DAY, 0 @ V17: a wrong answer's lockout is lifted either way
	releaseall
	end

Debug_Text_DragonGateOpen:
	.string "Tonight: {STR_VAR_1}.\n"
	.string "DRAGON GATE: closed. Open it?$"

Debug_Text_DragonGateLock:
	.string "Tonight: {STR_VAR_1}.\n"
	.string "DRAGON GATE: open. Lock it again?$"

Debug_Route104ClearedState::
	givemon SPECIES_TORCHIC, 15 @ V17 (Chase): this party for every start from here on
	givemon SPECIES_RALTS, 15
	givemon SPECIES_MACHOP, 15
	givemon SPECIES_ELECTRIKE, 15
	givemon SPECIES_BAGON, 15
	givemon SPECIES_KRABBY, 15
	call Debug_Petalburg_AfterScott
	setvar VAR_STARTER_MON, 1 @ Fire slot: TORCHIC
	setflag FLAG_PETALBURG_WOODS_SLAKOTH_GIVEN
	setflag FLAG_SEEN_WOODS_FROZEN_TIME_TEXT
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, 1 @ PHOTO_GRADE_PHOTOGRAPHED
	callnative Debug_SetPhotoGradeNative
	setflag FLAG_PHOTOGRAPHED_PETALBURG_WOODS_BRELOOM
	setflag FLAG_HIDE_PETALBURG_WOODS_BRELOOM
	setflag FLAG_CLUE_TREE_OF_LIFE
	settrainerflag TRAINER_GRUNT_PETALBURG_WOODS
	setflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	setflag FLAG_CLUE_MAGMA_RED_GLOW
	setflag FLAG_PETALBURG_WOODS_NORTH_LOG_CLEARED
	setflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	setflag FLAG_PETALBURG_WOODS_MEWTWO_SEEN
	setflag FLAG_CLUE_WOODS_WATCHER
	setflag FLAG_ENABLE_CHAINSAW_GUY_MATCH_CALL
	setflag FLAG_PETALBURG_WOODS_LYLE_APPROACHED
	settrainerflag TRAINER_JAMES_1
	settrainerflag TRAINER_CINDY_1
	settrainerflag TRAINER_BILLY
	settrainerflag TRAINER_DARIAN
	settrainerflag TRAINER_HALEY_1
	settrainerflag TRAINER_IVAN
	settrainerflag TRAINER_GINA_AND_MIA_1
	settrainerflag TRAINER_WINSTON_1
	additem ITEM_WAILMER_PAIL
	setflag FLAG_RECEIVED_WAILMER_PAIL
	additem ITEM_DOWSING_MACHINE @ V14 audit: the ROUTE 104 METAL DETECTOR gift (Core #60)
	setflag FLAG_RECEIVED_METAL_DETECTOR
	setvar VAR_ROUTE_LOCK_CLEARED_1, 1 @ L1 route lock: ROUTE 104 North (route 0) cleared
	return

@ RUSTBORO_02: everything up to entering the trainer school is done; 15+ species caught, party around Lv. 15.
@ Stands the player in front of the school door.
Debug_EventScript_RustboroBadgeChallenge::
	call Debug_RustboroBadgeChallengeState
	warp MAP_RUSTBORO_CITY, 14, 38
	waitstate
	end

Debug_RustboroBadgeChallengeState::
	call Debug_Route104ClearedState
	setcaughtmon SPECIES_HOOTHOOT
	setcaughtmon SPECIES_SLAKOTH
	setcaughtmon SPECIES_TAILLOW
	setcaughtmon SPECIES_LOTAD
	setcaughtmon SPECIES_SHROOMISH
	setcaughtmon SPECIES_POOCHYENA
	setcaughtmon SPECIES_ZIGZAGOON
	setcaughtmon SPECIES_WURMPLE
	setcaughtmon SPECIES_SILCOON
	setcaughtmon SPECIES_CASCOON
	setcaughtmon SPECIES_WINGULL
	setcaughtmon SPECIES_MARILL
	setcaughtmon SPECIES_SEEDOT
	setcaughtmon SPECIES_RALTS
	setflag FLAG_VISITED_RUSTBORO_CITY
	return

@ RUSTBORO_06 done: school beaten, STONE BADGE, DEVON CORP tour over (EXP BANK given, NINCADA out).
@ Stands the player outside DEVON CORP HQ.
Debug_EventScript_RustboroAfterTour::
	call Debug_RustboroAfterTourState
	warp MAP_RUSTBORO_CITY, 24, 22
	waitstate
	end

@ Scenes row 80: same state as after the tour, next to the smashed track.
Debug_EventScript_Route116Tracks::
	call Debug_RustboroAfterTourState
	warp MAP_ROUTE116, 31, 28
	waitstate
	end

@ Scenes rows 82-83: after the tour with the NINCADA beaten and HM CUT in the BAG (TORCHIC and KRABBY can learn it), on ROUTE 115
@ just south of the CUT trees. The COLLECTOR's offer is reset, so run this again to see him again. He autosaves.
Debug_EventScript_Route115::
	call Debug_RustboroAfterTourState
	setflag FLAG_PHOTOGRAPHED_RUSTBORO_NINCADA
	setflag FLAG_HIDE_RUSTBORO_NINCADA
	setflag FLAG_CLUE_RUSTBORO_NINCADA
	setflag FLAG_DEFEATED_RUSTBORO_NINCADA
	special UpdateBirchPhotoQuestCount
	additem ITEM_HM_CUT
	setflag FLAG_RECEIVED_HM_CUT
	clearflag FLAG_PINK_SLIP_DONE
	warp MAP_ROUTE115, 26, 71
	waitstate
	end

@ What the later story scene will call (the trigger isn't decided yet).
Debug_EventScript_HyperTrainRepairPoint::
	lockall
	call Common_EventScript_HyperTrainRepairPoint
	msgbox Debug_Text_HyperTrainRepairPoint, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_HyperTrainRepairPoint:
	.string "Phase 2 set. ROUTE 116 cleared before:\n"
	.string "the line is open now.\p"
	.string "Not cleared: the crew finishes right\n"
	.string "after the fight.$"

Debug_RustboroAfterTourState::
	call Debug_RustboroBadgeChallengeState
	settrainerflag TRAINER_SCHOOL_TWINS
	settrainerflag TRAINER_SCHOOL_FOSSIL
	settrainerflag TRAINER_SCHOOL_STATUS
	settrainerflag TRAINER_SCHOOL_INTIMIDATE
	settrainerflag TRAINER_SCHOOL_RANCHER
	settrainerflag TRAINER_RIVAL_SCHOOL
	settrainerflag TRAINER_RIVAL_SCHOOL_BRENDAN
	settrainerflag TRAINER_WALLY_SCHOOL
	call RustboroCity_EventScript_SetBadgeState
	setvar VAR_RUSTBORO_SCHOOL_STATE, 3
	setvar VAR_DEVON_TOUR_STATE, 5
	additem ITEM_EXP_EXTRACTOR
	setflag FLAG_RECEIVED_EXP_EXTRACTOR
	setflag FLAG_DEVON_TOUR_DONE
	clearflag FLAG_HIDE_RUSTBORO_NINCADA
	return

@ V14: NINCADA photographed and beaten (BIRCH's 3rd photo), 2nd starter and EV talk done (FLAG_RECEIVED_SECOND_STARTER).
@ Stands the player in BIRCH's lab, by the door: walk out to see DAD's talk (Story dialogue 3801).
Debug_EventScript_AfterSecondStarter::
	call Debug_RustboroAfterTourState
	setvar VAR_0x8004, SPECIES_NINCADA
	setvar VAR_0x8005, 1 @ PHOTO_GRADE_PHOTOGRAPHED
	callnative Debug_SetPhotoGradeNative
	setflag FLAG_PHOTOGRAPHED_RUSTBORO_NINCADA
	setflag FLAG_HIDE_RUSTBORO_NINCADA
	setflag FLAG_CLUE_RUSTBORO_NINCADA
	special UpdateBirchPhotoQuestCount
	givemon SPECIES_TREECKO, 15
	setflag FLAG_RECEIVED_SECOND_STARTER
	setflag FLAG_UNLOCKED_EV_VIEW
	setflag FLAG_ROUTE_COMPLETION_STARTED @ Story dialogue 3869 plays in the same visit
	clearflag FLAG_DAD_MOM_TALK_DONE
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 10
	waitstate
	end

@ Core #62: the EXP BANK (ITEM_EXP_EXTRACTOR) for testing; in the game BILL gives it on the DEVON CORP tour.
Debug_EventScript_GiveExpExtractor::
	additem ITEM_EXP_EXTRACTOR
	setflag FLAG_RECEIVED_EXP_EXTRACTOR
	msgbox Debug_Text_GotExpExtractor, MSGBOX_DEFAULT
	release
	end

Debug_Text_GotExpExtractor:
	.string "Got the EXP BANK.$"

@ Core #14: FLAG_UNLOCKED_EV_VIEW (normally a later PROF. BIRCH reveal).
Debug_EventScript_UnlockEvView::
	setflag FLAG_UNLOCKED_EV_VIEW
	msgbox Debug_Text_EvViewUnlocked, MSGBOX_DEFAULT
	release
	end

Debug_Text_EvViewUnlocked:
	.string "EVs now show on the SUMMARY screen\n"
	.string "and in the POKéDEX.$"

@ Scenes 91 (Core #68-#70).
Debug_EventScript_UnlockEvPopup::
	setflag FLAG_UNLOCKED_EV_POPUP
	msgbox Debug_Text_EvPopupUnlocked, MSGBOX_DEFAULT
	release
	end

Debug_Text_EvPopupUnlocked:
	.string "The EXP pop-up now shows EVs gained.$"

Debug_EventScript_ExpShareEvUpgrade::
	setflag FLAG_EXP_SHARE_EV_UPGRADE
	msgbox Debug_Text_ExpShareEvUpgrade, MSGBOX_DEFAULT
	release
	end

Debug_Text_ExpShareEvUpgrade:
	.string "EXP SHARE recipients now gain EVs\n"
	.string "(not at the level cap).$"

Debug_EventScript_StartRouteCompletion::
	setflag FLAG_ROUTE_COMPLETION_STARTED
	msgbox Debug_Text_RouteCompletionStarted, MSGBOX_DEFAULT
	release
	end

Debug_Text_RouteCompletionStarted:
	.string "Route AIDES are out. Leave this map\n"
	.string "and come back to see this map's AIDE.$"

Debug_EventScript_RouteCatchAll::
	special RouteCompletion_DebugCatchAll
	msgbox Debug_Text_RouteCatchAll, MSGBOX_DEFAULT
	release
	end

Debug_Text_RouteCatchAll:
	.string "Every species on this map is now\n"
	.string "marked as caught.$"

Debug_Opening_SetRespawnMale:
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	return

Debug_Opening_SetRespawnFemale:
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	return
