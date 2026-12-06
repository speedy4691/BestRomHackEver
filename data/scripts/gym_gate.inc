@ G2 gym gate. The text is set up in gStringVar4 by src/gym_gate.c before this runs.

GymGate_EventScript_Refuse::
	lockall
	msgbox gStringVar4, MSGBOX_DEFAULT
	releaseall
	end

@ Core #60: METAL DETECTOR beep (src/item_use.c MetalDetector_TryAlert puts the direction text in gStringVar4).
EventScript_MetalDetectorBeep::
	lockall
	playse SE_ITEMFINDER
	waitse
	msgbox gStringVar4, MSGBOX_DEFAULT
	releaseall
	end
