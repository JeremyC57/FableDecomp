// Leaf: ?GetCurrentDestination@CNavigatorAStar@@UBEABVC3DVector@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CNavigatorAStar); the local model
//   declares it public virtual const, returning const C3DVector&, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class C3DVector;
struct CNavigatorAStar { char pad[0x78]; char sub; virtual const C3DVector& GetCurrentDestination() const; };
const C3DVector& CNavigatorAStar::GetCurrentDestination() const { return *reinterpret_cast<const C3DVector*>(&this->sub); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?GetCurrentDestination@CNavigatorAStar@@UBEABVC3DVector@@XZ); evidence: RTTI vtable slot + PDB name set.
