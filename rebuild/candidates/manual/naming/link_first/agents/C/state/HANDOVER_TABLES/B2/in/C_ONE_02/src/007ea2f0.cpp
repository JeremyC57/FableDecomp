// NTargeting::GetTargetingPositionOnThing(const CWorld& world, const CThing& thing, float interpolate) -- the point to aim at on a thing: its first graphic-appearance targeting helper point (four helper names tried in order), else its interpolated physics position raised by a quarter unit; the interpolate is rescaled when bullet time applies to the thing
// Leaf: ?GetTargetingPositionOnThing@NTargeting@@YI?AVC3DVector@@ABVCWorld@@ABVCThing@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EA2F0, 411 bytes, __fastcall (hidden C3DVector result in ecx, world in edx), `ret 8`.
// Identity: Ego_r.pdb ?GetTargetingPositionOnThing@NTargeting@@YI?AVC3DVector@@ABVCWorld@@ABVCThing@@M@Z (0x007E4530).
// Callees: CThing::IsAffectedByBulletTime 0x004C9920, CBulletTimeManager::ConvertInterpolateToBulletTimeInterpolate 0x004C6010,
//   NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint 0x004C0560 (x4, index 0, flags 0x20) with the helper-name globals
//   0x013BAC50 ("TARGET_CURSOR_POINT"), 0x013BAC4C, 0x013BACDC, 0x013BAC48; 0.25f 0x0123078C. Inline: CWorld::GetBulletTimeManager,
//   CBulletTimeManager::IsBulletTimeActive (0x00419680's body), CTCPhysicsBase::GetPosition(float) (0x0049D150's body).
// TU: tc_targeted.cpp (FableWin.pdb). GetAllTargetPoints 0x007EA580 of the same file needs this body in sight; the unit of that row defines both,
//   and is included below with no code of its own (Option S).
#include "../src/compiled/00/7e/CTCTargeted_GetAllTargetPoints_007ea580.cpp"
