// CAIStateGroup_ApprenticeHero::LookAtLeaderBoard() -- walk to the leaderboard marker and study the leaderboard
// Leaf: ?LookAtLeaderBoard@CAIStateGroup_ApprenticeHero@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092AE70, length 354 bytes.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 ("Leaderboard" @ 0x01291BB0, "LeaderboardMarker" @ 0x01291B9C,
//          "ST_TRAINEE_LOOK_AT_MAP_TABLE" @ 0x01291B7C), the marker finder @ 0x00929FC0, ~CCharString @ 0x0099EAE0,
//          CTCPhysicsBase::GetBoundingInfo @ 0x006AF640, AIAction_MoveToPosProximity @ 0x0097E890, CIntelligentPointer<const
//          CThing>(CThing*) @ 0x0056C860 (built in the argument slot), AIAction_LookAtThing @ 0x0097D6F0,
//          CCreatureAction_PlayCombatAnimation @ 0x008B7FF0, AIAction_PerformActionAndWait @ 0x0097DB70, ~CCombatActionBase @ 0x0062E900.
// Globals: the leaderboard-in-use flag @ 0x013BB6B0 and the approach distance @ 0x013BB6AC (set to 0.5f), the look turn
//          speed LookFov @ 0x0138CBA8, a static float of the file in all three PDBs.
// Shape: both finds use block-scoped names in the same frame slot; a missing board or marker counts as success; the
//          approach distance global is written just before the walk (VC schedules the store among the pushes); the look
//          target is the converting intelligent pointer built in place; the animation string is block-scoped (it shares
//          the find names' slot) and its result a named bool returned as `failed ? false : true` (no `xor eax,eax`).
// Layout: engine/CAIStateGroup_ApprenticeHero.h behind engine/CAIStateGroupBase.h; the marker's physics at +0x60.
// NF51 (round 7): the AI state-group base, the apprentice class, the string, the intelligent pointer, the things, the physics
// component and the combat-animation action come from the shared headers, as in the same-TU sibling GoToLibrary 0x0092ACE0 (were
// local models). The callee 0x0097E890 is the protected
// ?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z
// (Ego_r.pdb / FableWin.pdb; _MOVETOPOSPROXIMITY) with the Ego_r enums of engine/fable_ai_action_enums.h; AIAction_LookAtThing 0x0097D6F0
// (_AIACTIONS) takes the shared CIntelligentPointer<const CThing>; AIAction_PerformActionAndWait 0x0097DB70 (_PERFORMACTION) takes the
// action by const reference; GetBoundingInfo 0x006AF640 is the header's const (C3DVector&, float&); the finder 0x00929FC0 is
// ?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z (_SCRIPTNAME). The function itself
// is declared by the overlay opt-in FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_LOOKATLEADERBOARD (protected, Ego_r.pdb / FableWin.pdb).
// Option S thin row: the unit is the row of PracticeSkills 0x0092A8A0, which reads the same LookFov; LookAtLeaderBoard stands there.
#include "../src/compiled/00/92/CAIStateGroupApprenticeHero_PracticeSkills_0092a8a0.cpp"
