// CTCCreatureGroupBoastingCrowd::EnterCrowdState(EBoastingCrowdState state) -- leave the current crowd state (pop one pushed hero opinion
// source, remove the pending opinion deed from the hero's log) and enter the new one: push its opinion source on the hero
// and log its opinion deed (state 0 kills the crowd thing); nothing happens when already in the state or in state 10
// Leaf: ?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@AAEXW4EBoastingCrowdState@1@@Z
// Retail 0x00784260, 614 bytes (`ret 4`, jump table at 0x007844C8).
// Option S thin row (N3 S1_ECS): Ego_r and FableWin both list EnterCrowdState and OnHeroLeaveBoastingArea (0x007846B0) in
//   tc_creature_group_boasting_crowd.obj, and retail inlines one EnterCrowdState call in OnHeroLeaveBoastingArea, so the body lives in
//   the 0x007846B0 unit (it already defined it there). The unit is included below with no code of its own and compiled with that
//   unit's catalog flags (none). The unit keeps this row's PDB names (EnterCrowdState private with the nested enum, AttachOpinionSource
//   const at 0x00700780); its EnterCrowdState is the one definition of this self. Earlier waves (C3DVector, CVectorMap headers) carry
//   over into the unit.
#include "../src/compiled/00/78/CTCCreatureGroupBoastingCrowd_OnHeroLeaveBoastingArea_007846b0.cpp"
