// CAIStateGroup_MinionGuardHeardYellForHelp::IsRunnable() -- runnable when FindYellForHelpEvent() (defined in the
// same translation unit and inlined) finds a "yell for help" message (type 11) from a living originator that this creature can see or hear.
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardHeardYellForHelp@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00910DA0, length 74 bytes (+ int3 padding): the body of the finder 0x00910D50
// followed by `test eax,eax ; setne al` (`return FindYellForHelpEvent() ? true : false;` -- the plain `!= 0` widens through `neg ; sbb ; neg`).
// Callees: PeekWorld @ 0x008FCFA0, CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<IsOfType, IsOriginatorAlive, CanBeSeenOrHeard>> @ 0x00910CF0.
// The row includes the unit of Update 0x00910DF0, which holds the finder, IsRunnable and Update.
// Pick-any: ??$IS_THING_DEAD@V?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@@@YI_NABV?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@@Z (39 bytes, unreferenced) comes with the unit of 0x00910DF0; the copy equals the one of that landed row.
#include "../src/compiled/00/91/CAIStateGroupMinionGuardHeardYellForHelp_Update_00910df0.cpp"
