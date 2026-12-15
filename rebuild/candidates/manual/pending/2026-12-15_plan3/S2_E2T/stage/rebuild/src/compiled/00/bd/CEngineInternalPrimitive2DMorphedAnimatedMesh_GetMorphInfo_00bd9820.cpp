// Leaf: ?GetMorphInfo@CEngineInternalPrimitive2DMorphedAnimatedMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitive2DMorphedAnimatedMesh); the local model
//   declares it public virtual, returning CEngineInternalPrimitiveMorphInfo*, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class CEngineInternalPrimitiveMorphInfo;
struct CEngineInternalPrimitive2DMorphedAnimatedMesh { char pad[0x14c]; CEngineInternalPrimitiveMorphInfo* sub; virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo(); };
CEngineInternalPrimitiveMorphInfo* CEngineInternalPrimitive2DMorphedAnimatedMesh::GetMorphInfo() { return (CEngineInternalPrimitiveMorphInfo*)&this->sub; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?GetMorphInfo@CEngineInternalPrimitive2DMorphedAnimatedMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ); evidence: RTTI vtable slot + PDB name set.
