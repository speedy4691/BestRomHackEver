@ RUSTBORO_02-04 (V14 layout): enter by the south mat; the 5 students queue up the middle aisle facing the north
@ door, as if waiting for ROXANNE. Talk to each in turn, south to north (V14): TWINS (double), DARIUS (INTIMIDATE),
@ HAZEL (STATUS), FLINT (FOSSIL), DUSTIN (RANCHER). Each steps into the gap in the desks beside it after losing. The wooden north door is the only
@ way into the fenced court on the RUSTBORO city map. A DEVON EXECUTIVE replaces the vanilla QUICK CLAW teacher.
@ No rebattles here (sNoRebattleMaps, src/battle_setup.c).
RustboroCity_PokemonSchool_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_PokemonSchool_OnTransition
	.byte 0

@ Beaten students stay in their niches.
RustboroCity_PokemonSchool_OnTransition:
	call_if_defeated TRAINER_SCHOOL_TWINS, RustboroCity_PokemonSchool_EventScript_SetTwinsAside
	call_if_defeated TRAINER_SCHOOL_FOSSIL, RustboroCity_PokemonSchool_EventScript_SetFossilAside
	call_if_defeated TRAINER_SCHOOL_STATUS, RustboroCity_PokemonSchool_EventScript_SetStatusAside
	call_if_defeated TRAINER_SCHOOL_INTIMIDATE, RustboroCity_PokemonSchool_EventScript_SetIntimidateAside
	call_if_defeated TRAINER_SCHOOL_RANCHER, RustboroCity_PokemonSchool_EventScript_SetRancherAside
	end

RustboroCity_PokemonSchool_EventScript_SetTwinsAside::
	setobjectxyperm LOCALID_SCHOOL_TWIN_A, 5, 14
	setobjectmovementtype LOCALID_SCHOOL_TWIN_A, MOVEMENT_TYPE_FACE_RIGHT
	return

RustboroCity_PokemonSchool_EventScript_SetFossilAside::
	setobjectxyperm LOCALID_SCHOOL_FOSSIL, 7, 8
	setobjectmovementtype LOCALID_SCHOOL_FOSSIL, MOVEMENT_TYPE_FACE_LEFT
	return

RustboroCity_PokemonSchool_EventScript_SetStatusAside::
	setobjectxyperm LOCALID_SCHOOL_STATUS, 7, 10
	setobjectmovementtype LOCALID_SCHOOL_STATUS, MOVEMENT_TYPE_FACE_LEFT
	return

RustboroCity_PokemonSchool_EventScript_SetIntimidateAside::
	setobjectxyperm LOCALID_SCHOOL_INTIMIDATE, 7, 12
	setobjectmovementtype LOCALID_SCHOOL_INTIMIDATE, MOVEMENT_TYPE_FACE_LEFT
	return

RustboroCity_PokemonSchool_EventScript_SetRancherAside::
	setobjectxyperm LOCALID_SCHOOL_RANCHER, 7, 6
	setobjectmovementtype LOCALID_SCHOOL_RANCHER, MOVEMENT_TYPE_FACE_LEFT
	return

@ Trainer dialogue rows 546-550. The TWINS have no post-battle line, so they repeat the defeat line.
RustboroCity_PokemonSchool_EventScript_Twins::
	trainerbattle_double TRAINER_SCHOOL_TWINS, RustboroCity_PokemonSchool_Text_TwinsIntro, RustboroCity_PokemonSchool_Text_TwinsDefeat, RustboroCity_PokemonSchool_Text_TwinsNotEnoughMons, RustboroCity_PokemonSchool_EventScript_TwinsStepAside
	msgbox RustboroCity_PokemonSchool_Text_TwinsDefeat, MSGBOX_AUTOCLOSE
	end

RustboroCity_PokemonSchool_EventScript_TwinsStepAside::
	applymovement LOCALID_SCHOOL_TWIN_A, RustboroCity_PokemonSchool_Movement_TwinStepAside
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_EventScript_Fossil::
	trainerbattle_single TRAINER_SCHOOL_FOSSIL, RustboroCity_PokemonSchool_Text_FossilIntro, RustboroCity_PokemonSchool_Text_FossilDefeat, RustboroCity_PokemonSchool_EventScript_FossilStepAside
	msgbox RustboroCity_PokemonSchool_Text_FossilPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_PokemonSchool_EventScript_FossilStepAside::
	applymovement LOCALID_SCHOOL_FOSSIL, RustboroCity_PokemonSchool_Movement_StepAside
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_EventScript_Status::
	trainerbattle_single TRAINER_SCHOOL_STATUS, RustboroCity_PokemonSchool_Text_StatusIntro, RustboroCity_PokemonSchool_Text_StatusDefeat, RustboroCity_PokemonSchool_EventScript_StatusStepAside
	msgbox RustboroCity_PokemonSchool_Text_StatusPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_PokemonSchool_EventScript_StatusStepAside::
	applymovement LOCALID_SCHOOL_STATUS, RustboroCity_PokemonSchool_Movement_StepAside
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_EventScript_Intimidate::
	trainerbattle_single TRAINER_SCHOOL_INTIMIDATE, RustboroCity_PokemonSchool_Text_IntimidateIntro, RustboroCity_PokemonSchool_Text_IntimidateDefeat, RustboroCity_PokemonSchool_EventScript_IntimidateStepAside
	msgbox RustboroCity_PokemonSchool_Text_IntimidatePostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_PokemonSchool_EventScript_IntimidateStepAside::
	applymovement LOCALID_SCHOOL_INTIMIDATE, RustboroCity_PokemonSchool_Movement_StepAside
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_EventScript_Rancher::
	trainerbattle_single TRAINER_SCHOOL_RANCHER, RustboroCity_PokemonSchool_Text_RancherIntro, RustboroCity_PokemonSchool_Text_RancherDefeat, RustboroCity_PokemonSchool_EventScript_RancherStepAside
	msgbox RustboroCity_PokemonSchool_Text_RancherPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_PokemonSchool_EventScript_RancherStepAside::
	applymovement LOCALID_SCHOOL_RANCHER, RustboroCity_PokemonSchool_Movement_StepAside
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_Movement_StepAside:
	walk_right
	walk_in_place_faster_left
	step_end

RustboroCity_PokemonSchool_Movement_TwinStepAside:
	walk_left
	walk_in_place_faster_right
	step_end

RustboroCity_PokemonSchool_EventScript_Blackboard::
	lockall
	msgbox RustboroCity_PokemonSchool_Text_BlackboardListsStatusChanges, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic::
	message RustboroCity_PokemonSchool_Text_ReadWhichTopic
	waitmessage
	multichoicegrid 8, 1, MULTI_STATUS_INFO, 3, FALSE
	switch VAR_RESULT
	case 0, RustboroCity_PokemonSchool_EventScript_Poison
	case 1, RustboroCity_PokemonSchool_EventScript_Paralysis
	case 2, RustboroCity_PokemonSchool_EventScript_Sleep
	case 3, RustboroCity_PokemonSchool_EventScript_Burn
	case 4, RustboroCity_PokemonSchool_EventScript_Freeze
	case 5, RustboroCity_PokemonSchool_EventScript_ExitTopicSelect
	case MULTI_B_PRESSED, RustboroCity_PokemonSchool_EventScript_ExitTopicSelect
	end

RustboroCity_PokemonSchool_EventScript_Poison::
	msgbox RustboroCity_PokemonSchool_Text_ExplainPoison, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Paralysis::
	msgbox RustboroCity_PokemonSchool_Text_ExplainParalysis, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Sleep::
	msgbox RustboroCity_PokemonSchool_Text_ExplainSleep, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Burn::
	msgbox RustboroCity_PokemonSchool_Text_ExplainBurn, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Freeze::
	msgbox RustboroCity_PokemonSchool_Text_ExplainFreeze, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_ExitTopicSelect::
	releaseall
	end

RustboroCity_PokemonSchool_Text_BlackboardListsStatusChanges:
	.string "The blackboard lists status changes\n"
	.string "that may affect POKéMON in battle.$"

RustboroCity_PokemonSchool_Text_ReadWhichTopic:
	.string "Which topic do you want to read?$"

RustboroCity_PokemonSchool_Text_ExplainPoison:
	.string "If a POKéMON is poisoned, it will\n"
	.string "steadily lose HP.\p"
	.string "The effects of poison remain after\n"
	.string "a battle.\p"
	.string "A poisoned POKéMON's HP will drop\n"
	.string "while it is traveling.\p"
	.string "Heal a poisoning using an ANTIDOTE.$"

RustboroCity_PokemonSchool_Text_ExplainParalysis:
	.string "If a POKéMON becomes paralyzed,\n"
	.string "its SPEED drops.\p"
	.string "It may also not be able to move while\n"
	.string "it is in battle.\p"
	.string "Paralysis remains after battle.\n"
	.string "Cure it using a PARLYZ HEAL.$"

RustboroCity_PokemonSchool_Text_ExplainSleep:
	.string "If a POKéMON falls asleep, it will be\n"
	.string "unable to attack.\p"
	.string "A POKéMON may wake up on its own,\n"
	.string "but if a battle ends while it is\l"
	.string "sleeping, it will stay asleep.\p"
	.string "Wake it up using an AWAKENING.$"

RustboroCity_PokemonSchool_Text_ExplainBurn:
	.string "A burn reduces ATTACK power, and it\n"
	.string "steadily reduces the victim's HP.\p"
	.string "A burn lingers after battle.\n"
	.string "Cure a burn using a BURN HEAL.$"

RustboroCity_PokemonSchool_Text_ExplainFreeze:
	.string "If a POKéMON is frozen, it becomes\n"
	.string "completely helpless.\p"
	.string "It will remain frozen after battle.\n"
	.string "Thaw it out using an ICE HEAL.$"

RustboroCity_PokemonSchool_Text_TwinsIntro:
	.string "KIM: We're top of our class!\p"
	.string "IRIS: Together, we're unbeatable!$"

RustboroCity_PokemonSchool_Text_TwinsDefeat:
	.string "KIM: No fair…\p"
	.string "IRIS: It's okay. We get two tries\n"
	.string "anyway.$"

RustboroCity_PokemonSchool_Text_TwinsNotEnoughMons:
	.string "KIM: We battle together!\n"
	.string "Come back with two POKéMON.$"

RustboroCity_PokemonSchool_Text_FossilIntro:
	.string "My dad got DEVON CORP to revive these\n"
	.string "fossils just for me.\p"
	.string "They've waited millions of years to\n"
	.string "beat you!$"

RustboroCity_PokemonSchool_Text_FossilDefeat:
	.string "Extinct again…$"

RustboroCity_PokemonSchool_Text_FossilPostBattle:
	.string "DEVON CORP can bring back any fossil.\p"
	.string "Imagine what else they can do.$"

RustboroCity_PokemonSchool_Text_StatusIntro:
	.string "You don't need to hit hard if your\n"
	.string "opponent can't move.$"

RustboroCity_PokemonSchool_Text_StatusDefeat:
	.string "I didn't plan for that.$"

RustboroCity_PokemonSchool_Text_StatusPostBattle:
	.string "Most TRAINERS just attack.\n"
	.string "That's why they lose to me.$"

RustboroCity_PokemonSchool_Text_IntimidateIntro:
	.string "Scared yet? You should be.$"

RustboroCity_PokemonSchool_Text_IntimidateDefeat:
	.string "…Okay, now I'm scared.$"

RustboroCity_PokemonSchool_Text_IntimidatePostBattle:
	.string "My POKéMON look tough.\n"
	.string "That's half the battle, right?$"

RustboroCity_PokemonSchool_Text_RancherIntro:
	.string "My family owns half the farms in\n"
	.string "HOENN.\p"
	.string "And my MILTANK never loses!$"

RustboroCity_PokemonSchool_Text_RancherDefeat:
	.string "MILTANK lost?!$"

RustboroCity_PokemonSchool_Text_RancherPostBattle:
	.string "Don't tell my dad about this.$"

@ Story dialogue 3798.
RustboroCity_PokemonSchool_EventScript_DevonExec::
	msgbox RustboroCity_PokemonSchool_Text_DevonExec, MSGBOX_NPC
	end

@ Story dialogue 3799: DEVON posters on the right wall.
RustboroCity_PokemonSchool_EventScript_Poster1::
	msgbox RustboroCity_PokemonSchool_Text_Poster1, MSGBOX_SIGN
	end

RustboroCity_PokemonSchool_EventScript_Poster2::
	msgbox RustboroCity_PokemonSchool_Text_Poster2, MSGBOX_SIGN
	end

RustboroCity_PokemonSchool_EventScript_Poster3::
	msgbox RustboroCity_PokemonSchool_Text_Poster3, MSGBOX_SIGN
	end

RustboroCity_PokemonSchool_Text_DevonExec:
	.string "DEVON EXECUTIVE: Welcome to the DEVON\n"
	.string "CORP trainer school.\p"
	.string "We only accept the top 0.5% of\n"
	.string "TRAINERS in HOENN.\p"
	.string "Don't get too comfortable.\n"
	.string "You're only a guest here.$"

RustboroCity_PokemonSchool_Text_Poster1:
	.string "DEVON CORP:\n"
	.string "POWERING HOENN'S FUTURE.$"

RustboroCity_PokemonSchool_Text_Poster2:
	.string "TODAY'S STUDENTS.\n"
	.string "TOMORROW'S GYM LEADERS.$"

RustboroCity_PokemonSchool_Text_Poster3:
	.string "A DEVON GRADUATE\n"
	.string "NEVER LOSES TWICE.$"
