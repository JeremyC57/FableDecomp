// CTCTargeted::GetTargetPoint(long index, float radius) const -- the indexed targeting helper point of the owner's graphic appearance when there is one, else the generic fire point at the owner
// Leaf: ?GetTargetPoint@CTCTargeted@@QBE?AVC3DVector@@JM@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EA490, length 116 bytes (`ret 0Ch`, C3DVector through the hidden pointer).
// Callees: CTCGraphicAppearance::GetHelperPoint(const CCharString&, long, unsigned long, C3DVector*, float) @ 0x004C0560 (the global helper
// name @ 0x013BAC50, flags 0x20, 1.0f), CTCBase::PeekWorld @ 0x00686A80, NTargeting::GetTargetingPositionOnThing(const CWorld&,
// const CThing&, float) @ 0x007EA2F0 (`__fastcall`, hidden C3DVector result in ecx, world in edx, `ret 8`; manifest "Creature::GetTargetFirePoint").
// Layout: CThing::PTCGraphicAppearance at retail +0x64 (PDB +0x74). CTCTargeted per engine/CTCTargeted.h (members unused here).
// Shape: the appearance is a named local read before the pushes; the helper point is a local returned through the user copy ctor (`fld X ; fstp [eax]`, Y/Z dword moves); the fallback passes the
// hidden pointer straight to the helper (args right to left: radius, thing, then the GetWorld call).
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAC50 TARGETING_CURSOR_POSITION_NAME (global, const; initializer 0x0121E700), was g_TargetHelperName.
// TU: tc_targeted.cpp (FableWin.pdb). GetAllTargetPoints 0x007EA580 of the same file needs this body in sight; the unit of that row defines both,
//   and is included below with no code of its own (Option S).
#include "../src/compiled/00/7e/CTCTargeted_GetAllTargetPoints_007ea580.cpp"
