#ifndef GUARD_CONFIG_BUTTON_SHORTCUTS_H
#define GUARD_CONFIG_BUTTON_SHORTCUTS_H

// BestRomHackEver Feature Plan Core #64: button shortcuts.

// Overworld: L and R can each have a BAG item registered, like SELECT. In the BAG, REGISTER asks which button
// (SELECT, L or R); an item sits on one button at a time and DESELECT clears it. An empty L or R does nothing.
// SELECT is saved in SaveBlock1 (registeredItem), L and R in VAR_REGISTERED_ITEM_L / VAR_REGISTERED_ITEM_R.
// With the debug menu on (hold R + START), an item on R is used when R is let go, so the menu still opens.
#define OW_REGISTER_L_R_ITEMS      TRUE

// FALSE: the OPTION menu's BUTTON MODE offers only NORMAL and LR (no "L=A"). A save that had L=A plays as NORMAL.
// In battle, L stays the CAMERA (Photography) either way.
#define OPTIONS_ALLOW_L_EQUALS_A   FALSE

#endif // GUARD_CONFIG_BUTTON_SHORTCUTS_H
