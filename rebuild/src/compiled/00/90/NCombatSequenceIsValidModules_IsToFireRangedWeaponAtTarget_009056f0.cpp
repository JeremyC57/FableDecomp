// NCombatSequenceIsValidModules::IsToFireRangedWeaponAtTarget -- graded from the combat-sequence modules translation unit (Option S thin row)
// Leaf: ?IsToFireRangedWeaponAtTarget@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009056F0, 721 bytes, __fastcall (creature in ecx, target in edx), `ret`.
// Identity: Ego_r.pdb 0x0092C2C0 + FableWin.pdb 0x02B3C600 ?IsToFireRangedWeaponAtTarget@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z; referenced only by the landed CCombatSequenceBase::StatRegisterClass 0x008B08B0 (module table store).
// Callees: GetCombatTypeDef 0x00666D10, GetSubDef<CCombatAbilityUseProjectileWeaponDef> 0x006696B0, GetPRangedWeaponFromCreature 0x00905600,
//   CTCWeapon::IsProjectileWeaponLoaded 0x005DA980 / IsAimedForLongEnough 0x005DA490 (the sub-def's CombatAbility.SecondsDuration, +0x30),
//   NCreatureAI::IsThingRunningAwayFromCombat 0x00864CB0, NThingShot::GetCreatureFirePosAndOrientation 0x007BF000 / GetCreatureFireAtPos
//   0x007BEDF0, CThingFilter_IsInFOV ctor 0x006A7150 (25/360 = 0x3D8E38E4), GetAllThingsInRoughArea 0x00905D10, CTools::IsLineOfSight 0x00877840
//   (test 0x1F = TEST_ALL | TEST_PASSABILITY).
// TU: the body calls the anonymous-namespace helper GetPRangedWeaponFromCreature 0x00905600, so it lives in that row's file, included below
//   with no code of its own (the Option S thin-row pattern).
#include "../src/compiled/00/90/global_GetPRangedWeaponFromCreature_00905600.cpp"
