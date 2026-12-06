PetalburgCity_House2_MapScripts::
	.byte 0

PetalburgCity_House2_EventScript_Woman::
	msgbox PetalburgCity_House2_Text_NormanBecameGymLeader, MSGBOX_NPC
	end

PetalburgCity_House2_EventScript_SchoolKid::
	msgbox PetalburgCity_House2_Text_BattledNormanOnce, MSGBOX_NPC
	end

PetalburgCity_House2_Text_NormanBecameGymLeader:
	.string "NORMAN became our town's new\n"
	.string "GYM LEADER.\p"
	.string "I think he called his family over from\n"
	.string "somewhere far away.$"

PetalburgCity_House2_Text_BattledNormanOnce:
	.string "I battled NORMAN once, but, whew,\n"
	.string "he was way too strong.\p"
	.string "How would I put it?\p"
	.string "I just got the feeling that he\n"
	.string "lives for POKéMON.$"


@ "W5" on Chase's Petalburg map: the NATURE GUY and the IV/EV person replace the two NORMAN fans.
@ Playtest 2026-12-02: the nature guy no longer has a menu; he points to the NOTEBOOK natures page (Core #50).
PetalburgCity_House2_EventScript_NatureGuy::
	msgbox PetalburgCity_House2_Text_NatureNotebook, MSGBOX_NPC
	end

PetalburgCity_House2_EventScript_IVEVPerson::
	msgbox PetalburgCity_House2_Text_IVsAndEVs, MSGBOX_NPC
	end

PetalburgCity_House2_Text_NatureNotebook:
	.string "Every POKéMON has a nature. It raises\n"
	.string "one stat and lowers another.\p"
	.string "Your NOTEBOOK has a page for natures.\p"
	.string "Each time you catch or photograph\n"
	.string "a POKéMON with a nature you haven't\l"
	.string "seen before, that nature's page\l"
	.string "fills in!$"

PetalburgCity_House2_Text_IVsAndEVs:
	.string "IVs are how strong a POKéMON could get.\p"
	.string "Each stat gets a number from 0 to 31\n"
	.string "when you find it, and it never changes.\p"
	.string "EVs are what it learns from battling.\p"
	.string "Beat a fast POKéMON, and yours gets\n"
	.string "a little faster.\p"
	.string "A POKéMON can only learn so much,\n"
	.string "so pick your battles!$"
