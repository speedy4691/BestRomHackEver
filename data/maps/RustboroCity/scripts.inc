@ RUSTBORO (PR: Rustboro content). The DEVON GOODS / AQUA thief / MR. STONE chain is gone (RUSTBORO_09).
@ Trainer school court (RUSTBORO_02-05): the fenced court is only reachable through the school's back door
@ (the red door in its north wall, warp 13). MAY/BRENDAN (on deck) walks up and battles the player on entry, then WALLY, then ROXANNE gives the STONE BADGE if 15+
@ species are caught. BILL then walks the player to DEVON CORP HQ (VAR_RUSTBORO_SCHOOL_STATE 2) for the tour
@ (RustboroCity_DevonCorp_* maps). After the tour the red-eyed NINCADA (QUEST_BIRCH_PHOTOS 3/3) jumps in place at DEVON CORP HQ's north-west corner (19,8).
RustboroCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_OnFrame
	.byte 0

@ RUSTBORO_08: the GYM (now the 8th GYM) is locked. Its warp stays, so other maps' warp ids don't shift. V15: the
@ door is metatile 0x3A7, a copy of the door without the door behaviour: an animated door warps on a bump even
@ when it's solid, so the old "make it solid" fix still let the player in.

RustboroCity_OnTransition:
	setflag FLAG_VISITED_RUSTBORO_CITY
	call Common_EventScript_SetupRivalGfxId
	call RustboroCity_EventScript_SetNincadaBlocker
	call RustboroCity_EventScript_SetRareBerries
	call_if_ne VAR_RUSTBORO_SCHOOL_STATE, 2, RustboroCity_EventScript_HideBill
	call_if_eq VAR_RUSTBORO_SCHOOL_STATE, 2, RustboroCity_EventScript_SetBillWalkPos
	call_if_eq VAR_RUSTBORO_SCHOOL_STATE, 0, RustboroCity_EventScript_CheckCourtEntry
	call_if_ge VAR_RUSTBORO_SCHOOL_STATE, 1, RustboroCity_EventScript_SetRivalAside
	call_if_defeated TRAINER_WALLY_SCHOOL, RustboroCity_EventScript_SetWallyAside
	end

RustboroCity_EventScript_SetWallyAside::
	setobjectxyperm LOCALID_RUSTBORO_WALLY, 13, 29
	return

@ V14: after her battle the rival stands one step left of where she battled (RivalBackToSpot).
RustboroCity_EventScript_SetRivalAside::
	setobjectxyperm LOCALID_RUSTBORO_SCHOOL_RIVAL, 13, 31
	return

@ V14: the school's north door lands the player on the court tile (14,32) just outside it (a floor tile that
@ warps back on Down, like an interior's exit mat). The V13 red door tile made the player walk out SOUTH onto
@ the roof: arriving on any door tile always faces the player south (GetAdjustedInitialDirection, overworld.c).
@ With the rival not yet beaten, VAR_TEMP_2 makes the rival walk up (OnFrame runs once the player has control).
RustboroCity_EventScript_CheckCourtEntry::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 14, Common_EventScript_NopReturn
	goto_if_ne VAR_0x8005, 32, Common_EventScript_NopReturn
	setvar VAR_TEMP_2, 1
	return

RustboroCity_EventScript_HideBill::
	setflag FLAG_TEMP_11
	return

RustboroCity_EventScript_SetBillWalkPos::
	setobjectxyperm LOCALID_RUSTBORO_BILL, 15, 38
	setobjectmovementtype LOCALID_RUSTBORO_BILL, MOVEMENT_TYPE_FACE_LEFT
	return

RustboroCity_OnFrame:
	map_script_2 VAR_RUSTBORO_SCHOOL_STATE, 2, RustboroCity_EventScript_BillLeadsToDevon
	map_script_2 VAR_TEMP_2, 1, RustboroCity_EventScript_SchoolRivalTrigger
	.2byte 0

@ ---------------------------------------------------------------- school court
@ V14 court: ROXANNE on her stage (14,27), WALLY in front of her (14,29), the rival behind WALLY (14,30), all
@ facing her. The rival turns round and walks up to the player at the door (no hailing from afar), then goes
@ back in line after the battle.
RustboroCity_EventScript_SchoolRivalTrigger::
	lockall
	setvar VAR_TEMP_2, 0
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_SCHOOL_RIVAL, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_RUSTBORO_SCHOOL_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_SCHOOL_RIVAL, RustboroCity_Movement_RivalWalkUpToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox RustboroCity_Text_SchoolRivalIntro, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_BattleSchoolMay
	call_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_BattleSchoolBrendan
	setvar VAR_RUSTBORO_SCHOOL_STATE, 1
	applymovement LOCALID_RUSTBORO_SCHOOL_RIVAL, RustboroCity_Movement_RivalBackToSpot
	waitmovement 0
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

RustboroCity_Movement_RivalWalkUpToPlayer:
	walk_down
	step_end

@ V14: one step LEFT, out of the player's way (not back in line behind WALLY).
RustboroCity_Movement_RivalBackToSpot:
	walk_left
	walk_in_place_faster_up
	step_end

RustboroCity_EventScript_BattleSchoolMay::
	trainerbattle_no_intro TRAINER_RIVAL_SCHOOL, RustboroCity_Text_SchoolRivalDefeat
	return

RustboroCity_EventScript_BattleSchoolBrendan::
	trainerbattle_no_intro TRAINER_RIVAL_SCHOOL_BRENDAN, RustboroCity_Text_SchoolRivalDefeat
	return

RustboroCity_EventScript_SchoolRival::
	msgbox RustboroCity_Text_SchoolRivalPostBattle, MSGBOX_NPC
	end

RustboroCity_EventScript_Wally::
	trainerbattle_single TRAINER_WALLY_SCHOOL, RustboroCity_Text_WallyIntro, RustboroCity_Text_WallyDefeat, RustboroCity_EventScript_WallyStepAside
	msgbox RustboroCity_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

@ RUSTBORO_05: ROXANNE gives the badge only after WALLY, and only with 15+ species caught (src/gym_gate.c).
RustboroCity_EventScript_Roxanne::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, RustboroCity_EventScript_RoxanneAfterBadge
	goto_if_defeated TRAINER_WALLY_SCHOOL, RustboroCity_EventScript_RoxanneAfterWally
	msgbox RustboroCity_Text_RoxanneWelcome, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_RoxanneAfterWally::
	specialvar VAR_RESULT, CheckSchoolBadgeGate
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_EventScript_RoxanneNotEnoughSpecies
	msgbox RustboroCity_Text_RoxanneGiveBadge, MSGBOX_DEFAULT
	message RustboroCity_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	call RustboroCity_EventScript_SetBadgeState
	special BufferCurrentLevelCap
	msgbox RustboroCity_Text_RoxanneNewCap, MSGBOX_DEFAULT
	closemessage
	goto RustboroCity_EventScript_BillArrives
	end

@ Story dialogue 3774 then 3779, every time.
RustboroCity_EventScript_RoxanneNotEnoughSpecies::
	closemessage
	delay 20
	pokenavcall RustboroCity_Text_BirchBadgeGateCall
	waitmessage
	closemessage
	msgbox RustboroCity_Text_RoxanneBirchRules, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_RoxanneAfterBadge::
	msgbox RustboroCity_Text_RoxanneGoodLuck, MSGBOX_DEFAULT
	release
	end

@ What beating the RUSTBORO GYM used to set. Also used by the debug start "RB after DEVON tour".
RustboroCity_EventScript_SetBadgeState::
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	return

@ After beating him WALLY steps out of line, away from the player, so the player can reach ROXANNE's stage.
RustboroCity_EventScript_WallyStepAside::
	msgbox RustboroCity_Text_WallyPostBattle, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 13, RustboroCity_EventScript_WallyStepRight
	applymovement LOCALID_RUSTBORO_WALLY, RustboroCity_Movement_WallyStepLeft
	waitmovement 0
	release
	end

RustboroCity_EventScript_WallyStepRight::
	applymovement LOCALID_RUSTBORO_WALLY, RustboroCity_Movement_WallyStepRight
	waitmovement 0
	release
	end

RustboroCity_Movement_WallyStepLeft:
	walk_left
	walk_in_place_faster_up
	step_end

RustboroCity_Movement_WallyStepRight:
	walk_right
	walk_in_place_faster_up
	step_end

@ BILL comes out of the school's back door (14,32) and walks up beside the player at ROXANNE's stage, on the side
@ WALLY isn't standing on (Story dialogue 3782).
RustboroCity_EventScript_BillArrives::
	delay 20
	addobject LOCALID_RUSTBORO_BILL
	getobjectxy LOCALID_RUSTBORO_WALLY, CURRENT_POSITION, VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 15, RustboroCity_EventScript_BillToLeftSide
	applymovement LOCALID_RUSTBORO_BILL, RustboroCity_Movement_BillToCourt
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto RustboroCity_EventScript_BillTalk
	end

RustboroCity_EventScript_BillToLeftSide::
	applymovement LOCALID_RUSTBORO_BILL, RustboroCity_Movement_BillToCourtLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
RustboroCity_EventScript_BillTalk::
	msgbox RustboroCity_Text_BillArrives, MSGBOX_DEFAULT
	closemessage
	setvar VAR_RUSTBORO_SCHOOL_STATE, 2
	warp MAP_RUSTBORO_CITY, 14, 38
	waitstate
	release
	end

@ BILL leads the player from the school door along the road and up to DEVON CORP HQ (Story dialogue 3784),
@ then they go in the front door (VAR_DEVON_TOUR_STATE 1): V14, the walk goes on in the lobby (DevonCorp_1F).
RustboroCity_EventScript_BillLeadsToDevon::
	lockall
	applymovement LOCALID_RUSTBORO_BILL, RustboroCity_Movement_BillWalkRoad
	applymovement LOCALID_PLAYER, RustboroCity_Movement_PlayerWalkRoad
	waitmovement 0
	msgbox RustboroCity_Text_BillWalkToHQ, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_BILL, RustboroCity_Movement_WalkUp15
	applymovement LOCALID_PLAYER, RustboroCity_Movement_WalkUp15
	waitmovement 0
	applymovement LOCALID_RUSTBORO_BILL, Common_Movement_WalkUp
	waitmovement 0
	removeobject LOCALID_RUSTBORO_BILL
	setvar VAR_RUSTBORO_SCHOOL_STATE, 3
	setvar VAR_DEVON_TOUR_STATE, 1
	warp MAP_RUSTBORO_CITY_DEVON_CORP_1F, 0
	waitstate
	releaseall
	end

RustboroCity_Movement_BillToCourt:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	step_end

RustboroCity_Movement_BillToCourtLeft:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

@ V14: DEVON EXECUTIVES watching from the side of the court (flavour; Claude draft lines).
RustboroCity_EventScript_CourtExec1::
	msgbox RustboroCity_Text_CourtExec1, MSGBOX_NPC
	end

RustboroCity_EventScript_CourtExec2::
	msgbox RustboroCity_Text_CourtExec2, MSGBOX_NPC
	end

RustboroCity_EventScript_CourtExec3::
	msgbox RustboroCity_Text_CourtExec3, MSGBOX_NPC
	end

RustboroCity_Text_CourtExec1:
	.string "DEVON EXECUTIVE: ROXANNE runs a tight\n"
	.string "ship. We like that.$"

RustboroCity_Text_CourtExec2:
	.string "DEVON EXECUTIVE: Every TRAINER on this\n"
	.string "court is a DEVON investment.$"

RustboroCity_Text_CourtExec3:
	.string "The DEVON EXECUTIVE is taking notes\n"
	.string "and doesn't look up.$"

RustboroCity_Movement_BillWalkRoad:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_in_place_faster_down
	step_end

RustboroCity_Movement_PlayerWalkRoad:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

RustboroCity_Movement_WalkUp15:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ ---------------------------------------------------------------- exit to ROUTE 115 (Scenes row 82 (3))
@ Open until the DEVON tour. Then a DEVON EMPLOYEE turns the player back until the red-eyed NINCADA is beaten.
@ V17: after that he stays, but no longer blocks.
RustboroCity_EventScript_SetNincadaBlocker::
	setflag FLAG_TEMP_12
	goto_if_unset FLAG_DEVON_TOUR_DONE, Common_EventScript_NopReturn
	call_if_set FLAG_HIDE_RUSTBORO_NINCADA, RustboroCity_EventScript_SetNincadaDefeated @ saves from before this flag
	clearflag FLAG_TEMP_12
	return

RustboroCity_EventScript_SetNincadaDefeated::
	setflag FLAG_DEFEATED_RUSTBORO_NINCADA
	return

RustboroCity_EventScript_NincadaBlocker::
	goto_if_set FLAG_DEFEATED_RUSTBORO_NINCADA, RustboroCity_EventScript_NincadaBlockerThanks
	msgbox RustboroCity_Text_NincadaRanPast, MSGBOX_NPC
	end

RustboroCity_EventScript_NincadaBlockerThanks::
	msgbox RustboroCity_Text_NincadaBlockerThanks, MSGBOX_NPC
	end

RustboroCity_EventScript_NincadaBlockerTrigger::
	goto_if_unset FLAG_DEVON_TOUR_DONE, RustboroCity_EventScript_NorthGateOpen
	goto_if_set FLAG_DEFEATED_RUSTBORO_NINCADA, RustboroCity_EventScript_NorthGateOpen
	lockall
	applymovement LOCALID_RUSTBORO_NINCADA_BLOCKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RustboroCity_Text_NincadaRanPast, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	applymovement LOCALID_RUSTBORO_NINCADA_BLOCKER, Common_Movement_FaceDown
	waitmovement 0
	releaseall
	end

@ Story dialogue 3816.
RustboroCity_Text_NincadaRanPast:
	.string "DEVON EMPLOYEE: Holy crap, that\n"
	.string "NINCADA just ran right past me toward\l"
	.string "HQ! Help!$"

@ Story dialogue 3823.
RustboroCity_Text_NincadaBlockerThanks:
	.string "DEVON EMPLOYEE: Thanks! I was\n"
	.string "terrified.$"

RustboroCity_EventScript_NorthGateOpen::
	end

@ Scenes row 80: a guard on the road to ROUTE 116 (he fills one lane, the trigger is the other).
RustboroCity_EventScript_EastGuard::
	msgbox RustboroCity_Text_Route116Closed, MSGBOX_NPC
	end

RustboroCity_EventScript_EastExitTrigger::
	goto_if_set FLAG_DEVON_TOUR_DONE, RustboroCity_EventScript_NorthGateOpen
	lockall
	applymovement LOCALID_RUSTBORO_EAST_GUARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RustboroCity_Text_Route116Closed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	applymovement LOCALID_RUSTBORO_EAST_GUARD, Common_Movement_FaceLeft
	waitmovement 0
	releaseall
	end

RustboroCity_Text_Route116Closed:
	.string "Sorry, ROUTE 116 is closed for track\n"
	.string "maintenance.$"

@ QUEST_BIRCH_PHOTOS 3/3. Lv. 13 with two "late" moves: METAL CLAW (NINCADA learn it at Lv. 25) and DIG
@ (Lv. 40 / TM). Won with a photo: the sprite goes, then the NOTEBOOK note, then BIRCH's call (3792).
RustboroCity_EventScript_RedEyedNincada::
	lock
	faceplayer
	playmoncry SPECIES_NINCADA, CRY_MODE_NORMAL
	waitmoncry
	setwildbattle SPECIES_NINCADA, 13
	callnative RedEyed_SetWildLeadRedEyed
	setvar VAR_0x8004, MOVE_METAL_CLAW
	setvar VAR_0x8005, MOVE_DIG
	setvar VAR_0x8006, MOVE_SAND_ATTACK
	setvar VAR_0x8007, MOVE_FALSE_SWIPE
	callnative RedEyed_SetWildLeadMoves
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, RustboroCity_EventScript_RedEyedNincadaStays
	setflag FLAG_DEFEATED_RUSTBORO_NINCADA
	goto_if_unset FLAG_PHOTOGRAPHED_RUSTBORO_NINCADA, RustboroCity_EventScript_RedEyedNincadaStays
	setflag FLAG_HIDE_RUSTBORO_NINCADA
	removeobject LOCALID_RUSTBORO_NINCADA
	goto_if_set FLAG_CLUE_RUSTBORO_NINCADA, RustboroCity_EventScript_RedEyedNincadaClueDone
	delay 30
	msgbox gText_AddedNoteToNotebook, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_CLUE_RUSTBORO_NINCADA
RustboroCity_EventScript_RedEyedNincadaClueDone::
	special UpdateBirchPhotoQuestCount
	delay 30
	pokenavcall RustboroCity_Text_BirchNincadaCall
	waitmessage
	closemessage
RustboroCity_EventScript_RedEyedNincadaStays::
	release
	end

@ ---------------------------------------------------------------- locked GYM (RUSTBORO_08)
RustboroCity_EventScript_GymDoor::
	msgbox RustboroCity_Text_GymLocked, MSGBOX_SIGN
	end

RustboroCity_EventScript_DevonEmployee2::
	lock
	faceplayer
	msgbox RustboroCity_Text_YoureNewAroundHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Woman::
	msgbox RustboroCity_Text_GymLeaderIsntEasyWithFire, MSGBOX_NPC
	end

RustboroCity_EventScript_Man1::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, RustboroCity_EventScript_Man1HaveBadge
	msgbox RustboroCity_Text_HaveYouChallengedGym, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Man1HaveBadge::
	msgbox RustboroCity_Text_HeyThatsRustborosGymBadge, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Boy2::
	lock
	faceplayer
	msgbox RustboroCity_Text_MrBrineyChasesPeeko, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Twin::
	msgbox RustboroCity_Text_WowYouHavePokemon, MSGBOX_NPC
	end

RustboroCity_EventScript_NinjaBoy::
	msgbox RustboroCity_Text_CatchRarePokemonIfIGoToSchool, MSGBOX_SIGN
	end

RustboroCity_EventScript_Route116Sign::
	msgbox RustboroCity_Text_Route116Sign, MSGBOX_SIGN
	end

RustboroCity_EventScript_DevonCorpSign::
	msgbox RustboroCity_Text_DevonCorpSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_GymSign::
	msgbox RustboroCity_Text_GymSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_DepartmentStoreSign::
	msgbox RustboroCity_Text_DepartmentStoreSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_CitySign::
	msgbox RustboroCity_Text_CitySign, MSGBOX_SIGN
	end

RustboroCity_EventScript_TrainersSchoolSign::
	msgbox RustboroCity_Text_TrainersSchoolSign, MSGBOX_SIGN
	end

@ V17: the DEVON owners' neighborhood.
RustboroCity_EventScript_OaksHouseSign::
	msgbox RustboroCity_Text_OaksHouseSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_BillsHouseSign::
	msgbox RustboroCity_Text_BillsHouseSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_UnknownHouseSign::
	msgbox RustboroCity_Text_UnknownHouseSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_CuttersHouseSign::
	msgbox RustboroCity_Text_CuttersHouse, MSGBOX_SIGN
	end

RustboroCity_EventScript_LittleBoy::
	lock
	faceplayer
	msgbox RustboroCity_Text_PokemonCanChangeLookFromExp, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTBORO_LITTLE_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox RustboroCity_Text_PokemonChangeShape, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTBORO_LITTLE_GIRL, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_EventScript_Man2::
	lock
	faceplayer
	msgbox RustboroCity_Text_TradePokemonGrowFast, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_PlayRivalMusic::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_PlayMayMusic
	goto_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_PlayBrendanMusic
	return

RustboroCity_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

RustboroCity_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

RustboroCity_EventScript_Boy1::
	msgbox RustboroCity_Text_YouCanHave2On2Battle, MSGBOX_NPC
	end


@ Trainer dialogue row 551 (same text for MAY and BRENDAN; {RIVAL} is MAY or BRENDAN by the player's gender).
RustboroCity_Text_SchoolRivalIntro:
	.string "{RIVAL}: {PLAYER}{KUN}! You made it this\n"
	.string "far too!\p"
	.string "I've been training nonstop.\n"
	.string "Let's see who's stronger now!$"

RustboroCity_Text_SchoolRivalDefeat:
	.string "You're really good…\p"
	.string "Go show WALLY he isn't the best at\n"
	.string "everything.$"

RustboroCity_Text_SchoolRivalPostBattle:
	.string "{RIVAL}: I still need a few more species\n"
	.string "before my dad lets me take the badge.$"

@ Trainer dialogue row 552.
RustboroCity_Text_WallyIntro:
	.string "WALLY: You again?\p"
	.string "This time I loaded up on RARE\n"
	.string "CANDIES.\p"
	.string "Let's get this over with.$"

RustboroCity_Text_WallyDefeat:
	.string "This is so stupid!\p"
	.string "My dad is going to hear about this!$"

RustboroCity_Text_WallyPostBattle:
	.string "WALLY: Enjoy your badge.\n"
	.string "My dad paid for it anyway.$"

@ Story dialogue 3778-3781.
RustboroCity_Text_RoxanneWelcome:
	.string "ROXANNE: Welcome to the trainer\n"
	.string "school.\p"
	.string "I'm running the GYM challenge from\n"
	.string "here this week.\p"
	.string "Beat my students, then come see me.$"

RustboroCity_Text_RoxanneBirchRules:
	.string "ROXANNE: Sounds like PROF. BIRCH has\n"
	.string "rules of his own.\p"
	.string "Come back when you're ready.$"

RustboroCity_Text_RoxanneGiveBadge:
	.string "ROXANNE: You beat WALLY? Impressive.\p"
	.string "Normally I make all challengers battle\n"
	.string "at my GYM, but they offered me a sum\l"
	.string "of money I just couldn't turn down.\p"
	.string "So here. This is yours.$"

RustboroCity_Text_ReceivedStoneBadge:
	.string "{PLAYER} received the STONE BADGE!$"

RustboroCity_Text_RoxanneNewCap:
	.string "Your POKéMON can now grow up to\n"
	.string "Lv. {STR_VAR_1}, and you can catch wild\l"
	.string "POKéMON up to Lv. {STR_VAR_1}.$"

RustboroCity_Text_RoxanneGoodLuck:
	.string "ROXANNE: Good luck out there.\p"
	.string "I'll be back in PETALBURG next week.$"

@ Story dialogue 3774.
RustboroCity_Text_BirchBadgeGateCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! Before you\n"
	.string "take that badge…\p"
	.string "You've only caught {STR_VAR_1} kinds of\n"
	.string "POKéMON so far.\p"
	.string "Studying POKéMON is more important\n"
	.string "than training them.\p"
	.string "Catch at least 15 different kinds,\n"
	.string "then go see ROXANNE again.\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

@ Story dialogue 3782.
RustboroCity_Text_BillArrives:
	.string "BILL: So you're {PLAYER}{KUN}!\n"
	.string "I've heard a lot about you.\p"
	.string "I'm BILL. Your mother is one of my\n"
	.string "best engineers.\p"
	.string "How about a tour of DEVON CORP?\n"
	.string "There's something there I think\l"
	.string "you'll want to see.\p"
	.string "Follow me!$"

@ Story dialogue 3784.
RustboroCity_Text_BillWalkToHQ:
	.string "BILL: Every GYM LEADER in HOENN\n"
	.string "trained at our school.\p"
	.string "Two members of the ELITE FOUR did\n"
	.string "too.\p"
	.string "The best TRAINERS in the region,\n"
	.string "made right here in RUSTBORO.$"

@ Access gates (RUSTBORO_12), VINNY-style push-back.
@ Story dialogue 3792.
RustboroCity_Text_BirchNincadaCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}!\n"
	.string "That's all 3!\p"
	.string "A NINCADA, right by the DEVON CORP\n"
	.string "fence…\p"
	.string "And look at its moves. A NINCADA that\n"
	.string "young shouldn't know those yet.\p"
	.string "Come back to my lab when you can.\n"
	.string "I have something for you.\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

@ Story dialogue 3793 (RUSTBORO_08).
RustboroCity_Text_GymSign:
	.string "RUSTBORO CITY POKéMON GYM\n"
	.string "LEADER: ???\p"
	.string "Open to TRAINERS with 7 BADGES.$"

RustboroCity_Text_GymLocked:
	.string "It's locked.$"

RustboroCity_Text_HaveYouChallengedGym:
	.string "Have you taken the POKéMON GYM\n"
	.string "challenge?\p"
	.string "When you get that shiny GYM BADGE\n"
	.string "in hand, I guess TRAINERS begin to\l"
	.string "realize what is required of them.$"

RustboroCity_Text_HeyThatsRustborosGymBadge:
	.string "Hey, that's RUSTBORO's GYM BADGE!\p"
	.string "Out of all the POKéMON GYM BADGES,\n"
	.string "RUSTBORO's is the coolest, I'd say.$"

RustboroCity_Text_YoureNewAroundHere:
	.string "Oh? Who might you be?\n"
	.string "You're a new face around these parts.\p"
	.string "Have you just transferred into the\n"
	.string "POKéMON TRAINER'S SCHOOL?$"

RustboroCity_Text_GymLeaderIsntEasyWithFire:
	.string "I challenged the GYM LEADER, but…\p"
	.string "It's not going to be easy winning with\n"
	.string "my FIRE-type POKéMON…\p"
	.string "FIRE-type POKéMON don't match up\n"
	.string "well against ROCK-type POKéMON…$"

RustboroCity_Text_MrBrineyChasesPeeko:
	.string "The old sailor MR. BRINEY lives in\n"
	.string "a cottage by the sea.\p"
	.string "He's always chasing after his PEEKO.$"

RustboroCity_Text_WowYouHavePokemon:
	.string "Wow, you have POKéMON with you, too.\p"
	.string "When I get bigger, I'm going to go\n"
	.string "places with POKéMON, too.$"

RustboroCity_Text_CatchRarePokemonIfIGoToSchool:
	.string "POKéMON TRAINER'S SCHOOL!\p"
	.string "If I go to this school, will I be able\n"
	.string "to catch rare POKéMON easily?$"

RustboroCity_Text_PokemonCanChangeLookFromExp:
	.string "If a POKéMON gains experience in\n"
	.string "battles, it can sometimes change in\l"
	.string "the way it looks.$"

RustboroCity_Text_PokemonChangeShape:
	.string "A POKéMON changes shape?\n"
	.string "If one did that, I would be shocked!$"

RustboroCity_Text_TradePokemonGrowFast:
	.string "A POKéMON you get in a trade from\n"
	.string "someone grows fast.\p"
	.string "But if you don't have certain GYM\n"
	.string "BADGES, it may not obey you…$"

RustboroCity_Text_Route116Sign:
	.string "ROUTE 116\n"
	.string "Hyper train line to MAUVILLE$"

RustboroCity_Text_DevonCorpSign:
	.string "DEVON CORPORATION\p"
	.string "“For all your living needs, we make\n"
	.string "it all.”$"

RustboroCity_Text_DepartmentStoreSign:
	.string "RUSTBORO DEPARTMENT STORE\n"
	.string "“Everything a TRAINER needs!”$"

RustboroCity_Text_CitySign:
	.string "RUSTBORO CITY\n"
	.string "Powered by DEVON CORP.$"

RustboroCity_Text_TrainersSchoolSign:
	.string "POKéMON TRAINER'S SCHOOL\p"
	.string "“We'll teach you anything about\n"
	.string "POKéMON!”$"

RustboroCity_Text_OaksHouseSign:
	.string "OAK's HOUSE$"

RustboroCity_Text_BillsHouseSign:
	.string "BILL's HOUSE$"

RustboroCity_Text_UnknownHouseSign:
	.string "???'s HOUSE$"

RustboroCity_Text_CuttersHouse:
	.string "CUTTER'S HOUSE$"

RustboroCity_Text_YouCanHave2On2Battle:
	.string "Did you know this?\p"
	.string "You can have a 2-on-2 battle even\n"
	.string "if you're not with another TRAINER.\p"
	.string "If you catch the eyes of two TRAINERS\n"
	.string "when you have two or more POKéMON,\l"
	.string "they'll both challenge you.\p"
	.string "Don't you think it'd be cool if you\n"
	.string "could beat two TRAINERS by yourself?$"

@ ---------------------------------------------------------------- OAK's WIFE's BERRY patch (Scenes row 82 (5))
@ For show: the plants can only be reached from the path north of them (y 14), and every one runs this script.
RustboroCity_EventScript_SetRareBerries::
	setflag FLAG_TEMP_13 @ OAK's WIFE is indoors
	setberrytree BERRY_TREE_RUSTBORO_LIECHI, BERRY_ID_LIECHI, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_GANLON, BERRY_ID_GANLON, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_SALAC, BERRY_ID_SALAC, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_PETAYA, BERRY_ID_PETAYA, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_APICOT, BERRY_ID_APICOT, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_LANSAT, BERRY_ID_LANSAT, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_STARF, BERRY_ID_STARF, BERRY_STAGE_BERRIES
	setberrytree BERRY_TREE_RUSTBORO_ENIGMA, BERRY_ID_ENIGMA, BERRY_STAGE_BERRIES
	return

@ She walks from the manor door (32,13) to the tile above the player, then goes back in.
RustboroCity_EventScript_RareBerry::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	playse SE_DOOR
	addobject LOCALID_RUSTBORO_OAKS_WIFE
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, Common_Movement_ExclamationMark
	waitmovement 0
	call_if_eq VAR_0x8004, 33, RustboroCity_EventScript_WifeRuns1
	call_if_eq VAR_0x8004, 34, RustboroCity_EventScript_WifeRuns2
	call_if_eq VAR_0x8004, 35, RustboroCity_EventScript_WifeRuns3
	call_if_eq VAR_0x8004, 36, RustboroCity_EventScript_WifeRuns4
	call_if_eq VAR_0x8004, 37, RustboroCity_EventScript_WifeRuns5
	call_if_eq VAR_0x8004, 38, RustboroCity_EventScript_WifeRuns6
	call_if_eq VAR_0x8004, 39, RustboroCity_EventScript_WifeRuns7
	call_if_eq VAR_0x8004, 40, RustboroCity_EventScript_WifeRuns8
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox RustboroCity_Text_OaksWife, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, RustboroCity_Movement_ShooedAway
	waitmovement 0
	call_if_eq VAR_0x8004, 33, RustboroCity_EventScript_WifeReturns1
	call_if_eq VAR_0x8004, 34, RustboroCity_EventScript_WifeReturns2
	call_if_eq VAR_0x8004, 35, RustboroCity_EventScript_WifeReturns3
	call_if_eq VAR_0x8004, 36, RustboroCity_EventScript_WifeReturns4
	call_if_eq VAR_0x8004, 37, RustboroCity_EventScript_WifeReturns5
	call_if_eq VAR_0x8004, 38, RustboroCity_EventScript_WifeReturns6
	call_if_eq VAR_0x8004, 39, RustboroCity_EventScript_WifeReturns7
	call_if_eq VAR_0x8004, 40, RustboroCity_EventScript_WifeReturns8
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_RUSTBORO_OAKS_WIFE
	releaseall
	end

RustboroCity_EventScript_WifeRuns1::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun1
	return

RustboroCity_EventScript_WifeReturns1::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn1
	return

RustboroCity_EventScript_WifeRuns2::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun2
	return

RustboroCity_EventScript_WifeReturns2::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn2
	return

RustboroCity_EventScript_WifeRuns3::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun3
	return

RustboroCity_EventScript_WifeReturns3::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn3
	return

RustboroCity_EventScript_WifeRuns4::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun4
	return

RustboroCity_EventScript_WifeReturns4::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn4
	return

RustboroCity_EventScript_WifeRuns5::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun5
	return

RustboroCity_EventScript_WifeReturns5::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn5
	return

RustboroCity_EventScript_WifeRuns6::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun6
	return

RustboroCity_EventScript_WifeReturns6::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn6
	return

RustboroCity_EventScript_WifeRuns7::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun7
	return

RustboroCity_EventScript_WifeReturns7::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn7
	return

RustboroCity_EventScript_WifeRuns8::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeRun8
	return

RustboroCity_EventScript_WifeReturns8::
	applymovement LOCALID_RUSTBORO_OAKS_WIFE, RustboroCity_Movement_WifeReturn8
	return

RustboroCity_Movement_WifeRun8:
	walk_right
RustboroCity_Movement_WifeRun7:
	walk_right
RustboroCity_Movement_WifeRun6:
	walk_right
RustboroCity_Movement_WifeRun5:
	walk_right
RustboroCity_Movement_WifeRun4:
	walk_right
RustboroCity_Movement_WifeRun3:
	walk_right
RustboroCity_Movement_WifeRun2:
	walk_right
RustboroCity_Movement_WifeRun1:
	walk_right
	walk_in_place_faster_down
	step_end

RustboroCity_Movement_WifeReturn8:
	walk_left
RustboroCity_Movement_WifeReturn7:
	walk_left
RustboroCity_Movement_WifeReturn6:
	walk_left
RustboroCity_Movement_WifeReturn5:
	walk_left
RustboroCity_Movement_WifeReturn4:
	walk_left
RustboroCity_Movement_WifeReturn3:
	walk_left
RustboroCity_Movement_WifeReturn2:
	walk_left
RustboroCity_Movement_WifeReturn1:
	walk_left
	walk_in_place_faster_up
	step_end

RustboroCity_Movement_ShooedAway:
	walk_left
	step_end

RustboroCity_EventScript_EnviousNeighbor::
	msgbox RustboroCity_Text_EnviousNeighbor, MSGBOX_NPC
	end

@ Story dialogue 3817-3818.
RustboroCity_Text_OaksWife:
	.string "OAK's WIFE: Excuse me!\n"
	.string "Those are NOT for you!\p"
	.string "Do you know how rare those BERRIES\n"
	.string "are?\p"
	.string "Shoo! Go on!$"

RustboroCity_Text_EnviousNeighbor:
	.string "Have you seen the BERRIES in that\n"
	.string "garden?\p"
	.string "I've never even heard of half of them.\p"
	.string "Must be nice being married to a DEVON\n"
	.string "CORP executive…$"

@ ---------------------------------------------------------------- Scenes rows 85-86: NPCs, shop, SCOTT, engineers' houses
@ Story dialogue 3851-3852.
RustboroCity_EventScript_TourGuide1::
	msgbox RustboroCity_Text_TourGuide1, MSGBOX_NPC
	end

RustboroCity_Text_TourGuide1:
	.string "TOUR GUIDE: Welcome to RUSTBORO, the\n"
	.string "city of tomorrow!\p"
	.string "Our hyper train will connect you to all\n"
	.string "of HOENN, free of charge.\p"
	.string "And the DEVON CORP trainer school\n"
	.string "turns out the finest TRAINERS in the\l"
	.string "region.$"

RustboroCity_EventScript_TourGuide2::
	msgbox RustboroCity_Text_TourGuide2, MSGBOX_NPC
	end

RustboroCity_Text_TourGuide2:
	.string "TOUR GUIDE: Don't miss the LIBRARY. It's\n"
	.string "the oldest building in town!\p"
	.string "North of DEVON CORP HQ is where the\n"
	.string "company's leadership lives. Lovely\l"
	.string "gardens.\p"
	.string "Look, but don't touch!$"

@ Story dialogue 3859. Only the player's old house is open.
RustboroCity_EventScript_OldHouseSign::
	msgbox RustboroCity_Text_OldHouseSign, MSGBOX_SIGN
	end

RustboroCity_Text_OldHouseSign:
	.string "LEAD SOFTWARE ENGINEER$"

RustboroCity_EventScript_PCOperationsHouseSign::
	msgbox RustboroCity_Text_PCOperationsHouseSign, MSGBOX_SIGN
	end

RustboroCity_Text_PCOperationsHouseSign:
	.string "HEAD OF PC OPERATIONS$"

RustboroCity_EventScript_ChiefEngineerHouseSign::
	msgbox RustboroCity_Text_ChiefEngineerHouseSign, MSGBOX_SIGN
	end

RustboroCity_Text_ChiefEngineerHouseSign:
	.string "HYPER TRAIN CHIEF ENGINEER$"

RustboroCity_EventScript_AdmissionsHouseSign::
	msgbox RustboroCity_Text_AdmissionsHouseSign, MSGBOX_SIGN
	end

RustboroCity_Text_AdmissionsHouseSign:
	.string "DIRECTOR OF TRAINER SCHOOL\nADMISSIONS$"

RustboroCity_EventScript_LockedHouse::
	msgbox RustboroCity_Text_GymLocked, MSGBOX_SIGN
	end

@ Story dialogue 3854. The price (RARE CANDY only here) is in src/shop.c, sMapItemPrices.
RustboroCity_EventScript_DevonCandySeller::
	lock
	faceplayer
	msgbox RustboroCity_Text_DevonCandySeller, MSGBOX_DEFAULT
	closemessage
	pokemart RustboroCity_Pokemart_DevonCandySeller
	release
	end

	.align 2
RustboroCity_Pokemart_DevonCandySeller:
	.2byte ITEM_RARE_CANDY
	pokemartlistend

RustboroCity_Text_DevonCandySeller:
	.string "RARE CANDIES, fresh from the factory!\p"
	.string "The MART adds its own markup. Buy from\n"
	.string "me, and I'll cut you a deal.$"

@ Story dialogue 3856-3857: the TM for 15 species with an AMAZING photo grade. His hide flag is the gift flag.
RustboroCity_EventScript_Scott::
	lock
	faceplayer
	specialvar VAR_RESULT, GetAmazingSpeciesCountSpecial
	goto_if_ge VAR_RESULT, 15, RustboroCity_EventScript_ScottGivesTM
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox RustboroCity_Text_ScottAsk, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_ScottGivesTM::
	msgbox RustboroCity_Text_ScottAmazing, MSGBOX_DEFAULT
	giveitem ITEM_TM_FALSE_SWIPE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_FALSE_SWIPE
	msgbox RustboroCity_Text_ScottExplain, MSGBOX_DEFAULT
	closemessage
	@ He leaves east along the road; a player standing east of him is walked around.
	call_if_eq VAR_FACING, DIR_WEST, RustboroCity_EventScript_ScottStepAround
	applymovement LOCALID_RUSTBORO_SCOTT, RustboroCity_Movement_ScottLeaves
	waitmovement 0
	removeobject LOCALID_RUSTBORO_SCOTT
	release
	end

RustboroCity_EventScript_ScottStepAround::
	applymovement LOCALID_RUSTBORO_SCOTT, Common_Movement_WalkDown
	waitmovement 0
	return

RustboroCity_Movement_ScottLeaves:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RustboroCity_Text_ScottAsk:
	.string "SCOTT: Fancy seeing you here, {PLAYER}!\p"
	.string "Get AMAZING pictures of 15 different\n"
	.string "kinds of POKéMON, and I'll have\l"
	.string "something special for you.\p"
	.string "You've got {STR_VAR_1} so far.$"

RustboroCity_Text_ScottAmazing:
	.string "SCOTT: 15 AMAZING pictures! I knew you\n"
	.string "had it in you.\p"
	.string "Here, this'll help you catch the ones\n"
	.string "you want without knocking them out.$"

RustboroCity_Text_ScottExplain:
	.string "FALSE SWIPE always leaves the foe with\n"
	.string "at least 1 HP.\p"
	.string "See you around, {PLAYER}!$"

@ ---------------------------------------------------------------- Stairs in houses without an upper floor yet (Scenes row 88)
@ Story dialogue 3866. House4 uses line B, Flat3 line C; line A ("Sorry, upstairs is private.") is for the next house.
RustboroCity_EventScript_StairsBlockerB::
	msgbox RustboroCity_Text_StairsBlockerB, MSGBOX_NPC
	end

RustboroCity_EventScript_StairsBlockerC::
	msgbox RustboroCity_Text_StairsBlockerC, MSGBOX_NPC
	end

RustboroCity_Text_StairsBlockerB:
	.string "My kids are asleep up there. Please keep\n"
	.string "it down.$"

RustboroCity_Text_StairsBlockerC:
	.string "That's my roommate's floor. He doesn't\n"
	.string "like visitors.$"
