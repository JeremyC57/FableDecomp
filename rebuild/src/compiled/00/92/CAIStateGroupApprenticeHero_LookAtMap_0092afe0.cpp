// CAIStateGroup_ApprenticeHero::LookAtMap() -- walk to the guild map, turn to it and play the trainee look-at-map animation; true when there is no map
// Grade: RELOCATION_MATCH -- retry wave 2 (sec4): the remembered map radius is a function-local static (its store
//   schedules after the radius argument push, an extern global's before) and the tail is if (... != 2) return false;
//   return true; (setne bl / sete al)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0092AFE0, 304 bytes (`ret`). Ego_r.pdb: ?LookAtMap@CAIStateGroup_ApprenticeHero@@IAE_NXZ.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("MainGuildMap" 0x01291BBC,
// "ST_TRAINEE_LOOK_AT_MAP_TABLE" 0x01291B7C), CAIStateGroup_ApprenticeHero::GetObjectWithScriptName(const CCharString&)
// 0x00929FC0 (manifest "CAIStateGroupBase_SelectRandomElement" is propagated), CTCPhysicsBase::GetBoundingInfo
// (C3DVector*, float*) 0x006AF640, AIAction_MoveToPosProximity 0x0097E890, AIAction_LookAtThing 0x0097D6F0 (by-value
// CIntelligentPointer<const CThing> built in its argument slot: ctor 0x00A01B10, vtable 0x01237F1C, SetPItem 0x00A01B90),
// CCreatureAction_PlayCombatAnimation(CThingCreatureBase*, const CCharString&, bool) 0x008B7FF0 / ~CCombatActionBase
// 0x0062E900, AIAction_PerformActionAndWait 0x0097DB70; globals: the last map radius 0x013BB6B4, the look-at turn
// speed LookFov 0x0138CBA8 (0.01f), a static float of the file in all three PDBs.
// Shape: implicit const char* -> CCharString temporaries (re-addressed with `lea`), `bool reached;` uninitialised in
// the high byte of a frame word, the move with the as-landed AIAction_MoveToPosProximity arguments, the look-at,
// then the animation action as an address-of-temporary (as the landed 0x009574D0) and `== 2` returned after the dtors.
// Leaf: ?LookAtMap@CAIStateGroup_ApprenticeHero@@IAE_NXZ
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
// NF51 (round 7): the AI state-group base, the apprentice class, the string, the intelligent pointer, the things, the physics
// component and the combat-animation action come from the shared headers, as in the same-TU sibling GoToLibrary 0x0092ACE0 (were
// local models). The callee 0x0097E890 is the protected
// ?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z
// (Ego_r.pdb / FableWin.pdb; _MOVETOPOSPROXIMITY) with the Ego_r enums of engine/fable_ai_action_enums.h; AIAction_LookAtThing 0x0097D6F0
// (_AIACTIONS) takes the shared CIntelligentPointer<const CThing>; AIAction_PerformActionAndWait 0x0097DB70 (_PERFORMACTION) takes the
// action by const reference; GetBoundingInfo 0x006AF640 is the header's const (C3DVector&, float&); the finder 0x00929FC0 is
// ?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z (_SCRIPTNAME). The function itself
// is declared by the overlay opt-in FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_LOOKATMAP (protected, Ego_r.pdb / FableWin.pdb).
// Option S thin row: the unit is the row of PracticeSkills 0x0092A8A0, which reads the same LookFov; LookAtMap stands there.
#include "../src/compiled/00/92/CAIStateGroupApprenticeHero_PracticeSkills_0092a8a0.cpp"
