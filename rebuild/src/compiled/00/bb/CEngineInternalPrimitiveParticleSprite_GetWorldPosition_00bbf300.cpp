// Leaf: ?GetWorldPosition@CEngineInternalPrimitiveParticleSprite@@UAE_NAAVC3DVector@@@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveParticleSprite); the local model
//   declares it public virtual, taking C3DVector&, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
struct Vec3 { int a, b, c; };
class C3DVector;
struct CEngineInternalPrimitiveParticleSprite { char pad[0x44]; Vec3 pos; virtual bool GetWorldPosition(C3DVector& out); };
bool CEngineInternalPrimitiveParticleSprite::GetWorldPosition(C3DVector& out) { *reinterpret_cast<Vec3*>(&out) = this->pos; return true; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?GetWorldPosition@CEngineInternalPrimitiveParticleSprite@@UAE_NAAVC3DVector@@@Z); evidence: RTTI vtable slot + PDB name set.
