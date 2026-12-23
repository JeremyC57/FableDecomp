// CAIStateGroup_MinionReactToTrespassing::IsStillRunnable(bool ignore_frame_check) -- every FRAMES_BETWEEN_CHECKING_IS_STILL_VALID frames
// Leaf: ?IsStillRunnable@CAIStateGroup_MinionReactToTrespassing@@AAE_N_N@Z
// Unit: Option S thin row of 0x009582D0, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
//   (unless told to skip the wait) check that the creature's home building is alive and that the creature's opinion of the hero still
//   holds a trespass deed (first, second or third) that is happening and targets that building
// Retail: Fable.exe (TLC, VC7.1) @ 0x009580E0, 295 bytes, thiscall.
// Identity (NF93 q11342 / q11348): Ego_r.pdb 0x0097CCD0 ?IsStillRunnable@CAIStateGroup_MinionReactToTrespassing@@AAE_N_N@Z (private); the
//   same body the landed Update 0x009582D0 expands in place (this row is that TU's out-of-line copy: its prologue, defines and the
//   IsStillRunnable body are copied from 0x009582D0 without `inline`). It calls the const member template
//   ??$FindMostRecentDeed@V?$CFilter_Bind2@..@@@CTCCreatureOpinionOfHero@@QBEPBVCOpinionDeed@@W4EOpinionDeedType@@..@Z 0x0092E630 three
//   times and reads the TU's anonymous-namespace FRAMES_BETWEEN_CHECKING_IS_STILL_VALID (0x0138D2D4, initialised 30; Ego_d static name).
//   Was the CAIStateGroup_MinionReactToTrespassing_Adapter stand-in over local CThing / CVectorMap / CFilter_Bind2 models, binding a
//   CTCCreatureOpinionOfHeroMethods stand-in and the made-up global g_TrespassCheckInterval.
#include "../src/compiled/00/95/CAIStateGroupMinionReactToTrespassing_Update_009582d0.cpp"
