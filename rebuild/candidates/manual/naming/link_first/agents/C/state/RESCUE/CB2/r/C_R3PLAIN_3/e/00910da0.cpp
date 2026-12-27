// CAIStateGroup_MinionGuardHeardYellForHelp::IsRunnable() -- runnable when FindYellForHelpEvent() (defined in the
// same translation unit and inlined) finds a "yell for help" message (type 11) from a living originator that this creature can see or hear.
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardHeardYellForHelp@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00910DA0, length 74 bytes (+ int3 padding): the 0x00910D50 finder
// body followed by `test eax,eax ; setne al` (`return FindYellForHelpEvent() ? true : false;` -- the plain `!= 0` widens through `neg ; sbb ; neg`).
// Callees: the state group's second world accessor @ 0x008FCFA0 (PBrain->ThingManager->World; the manifest's
// "CPlayer::GetCurrentMode" is a propagated label) whose message manager sits at +0x60, then
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<IsOfType, IsOriginatorAlive, CanBeSeenOrHeard>> @ 0x00910CF0
// taking the bound filter by pointer (`push`, `ret 4`).
// Shape: the filter is GFFilter_Bind3 of CMessageEventFilter_IsOfType(11), IsOriginatorAlive() and CanBeSeenOrHeard(creature): the three filter
// temporaries and the Bind3 of three references at +0xc..+0x14 live in the caller's frame until the call returns; the empty filter sits in
// the high byte of the first slot (`lea edx,[esp+3]`).
// The row includes the unit of Update 0x00910DF0, which holds the finder, IsRunnable and Update (engine/CAIStateGroup_MinionGuardHeardYellForHelp.h).
#include "../src/compiled/00/91/CAIStateGroupMinionGuardHeardYellForHelp_Update_00910df0.cpp"
