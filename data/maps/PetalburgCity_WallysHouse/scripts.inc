PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	.byte 0

@ NPCs row 1818 (2026-11-30): WALLY's dad is deleted. In vanilla he gave HM03 SURF here after NORMAN's gym
@ (VAR_PETALBURG_CITY_STATE 4); that state now just moves on so the town scene can't loop. SURF needs a new giver.
PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_SkipSurfScene
	.2byte 0

PetalburgCity_WallysHouse_EventScript_SkipSurfScene::
	setvar VAR_PETALBURG_CITY_STATE, 5
	end

@ Story dialogue row 3695: WALLY is BILL's son here and never comes home in this part of the story.
@ She's only here after the WALLY battle (FLAG_HIDE_WALLYS_HOUSE_MOM); before that she's in town.
PetalburgCity_WallysHouse_EventScript_WallysMom::
	msgbox PetalburgCity_WallysHouse_Text_YouveMetWally, MSGBOX_NPC
	end

PetalburgCity_WallysHouse_Text_YouveMetWally:
	.string "WALLY's MOM: Oh, you've met WALLY?\p"
	.string "I'm sorry. His father is never home,\n"
	.string "so he does whatever he wants.$"
