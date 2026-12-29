// Constant-return member: returns false. __fastcall this=ecx.
// Leaf: ?IsMovementBlockedAt@CObstacleNavigatorExternalInterface@@UBE_NABVC3DVector@@0AA_N1@Z
// Naming (N3 S1_LV1): the RTTI slot self (Ego_r + FableWin): virtual const, (const C3DVector&, const C3DVector&, bool&, bool&).
// Size mode: 0x004DF3C6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class C3DVector;
struct CObstacleNavigatorExternalInterface { virtual bool IsMovementBlockedAt(const C3DVector& a0, const C3DVector& a1, bool& a2, bool& a3) const; };
bool CObstacleNavigatorExternalInterface::IsMovementBlockedAt(const C3DVector& a0, const C3DVector& a1, bool& a2, bool& a3) const { return false; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?IsMovementBlockedAt@CObstacleNavigatorExternalInterface@@UBE_NABVC3DVector@@0AA_N1@Z); evidence: RTTI vtable slot + PDB name set.
