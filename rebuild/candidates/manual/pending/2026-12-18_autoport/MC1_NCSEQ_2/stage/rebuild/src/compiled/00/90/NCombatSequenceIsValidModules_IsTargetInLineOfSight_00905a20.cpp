// NCombatSequenceIsValidModules::IsTargetInLineOfSight -- graded from the combat-sequence modules translation unit (Option S thin row)
// Leaf: ?IsTargetInLineOfSight@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905A20, 516 bytes, __fastcall (creature in ecx, target in edx), `ret`.
// Identity: Ego_r.pdb 0x0092C5E0 + FableWin.pdb 0x02B3D490 ?IsTargetInLineOfSight@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z; referenced only by the landed CCombatSequenceBase::StatRegisterClass 0x008B08B0 (module table store).
// Callees: CThing::GetPos 0x004C73D0, CThing::PeekComponent 0x004C7A70, GetCombatTypeDef 0x00666D10 (CombatFOV +0xA4, / 360.0f),
//   CThingFilter_IsInFOV ctor 0x006A7150, GetAllThingsInRoughArea 0x00905D10, CTools::IsLineOfSight 0x00877840 (TEST_ALL); eye points 2.0f up.
// TU: lives in the GetPRangedWeaponFromCreature 0x00905600 file with its sibling predicates (Ego_r order), included below with no code of
//   its own (the Option S thin-row pattern).
#include "../src/compiled/00/90/global_GetPRangedWeaponFromCreature_00905600.cpp"
