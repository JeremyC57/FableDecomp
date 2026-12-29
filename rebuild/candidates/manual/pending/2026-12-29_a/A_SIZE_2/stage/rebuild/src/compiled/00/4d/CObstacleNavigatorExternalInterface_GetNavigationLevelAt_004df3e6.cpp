// Leaf: ?GetNavigationLevelAt@CObstacleNavigatorExternalInterface@@UBEJABVC3DVector@@@Z
// Naming (N3 S1_LV1): the RTTI slot self (one PDB: FableWin): virtual const, long, const C3DVector&.
// Size mode: 0x004DF3E6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class C3DVector;
struct CObstacleNavigatorExternalInterface { virtual long GetNavigationLevelAt(const C3DVector& pos) const; };
long CObstacleNavigatorExternalInterface::GetNavigationLevelAt(const C3DVector& pos) const { return 0; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?GetNavigationLevelAt@CObstacleNavigatorExternalInterface@@UBEJABVC3DVector@@@Z); evidence: RTTI vtable slot + PDB name set.
