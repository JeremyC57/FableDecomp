// Leaf: ?GetMorphInfo@CEngineInternalPrimitiveMorphedAnimatedMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveMorphedAnimatedMesh); the local model
//   declares it public virtual, returning CEngineInternalPrimitiveMorphInfo*, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class CEngineInternalPrimitiveMorphInfo;
struct CEngineInternalPrimitiveMorphedAnimatedMesh { char pad[0x124]; CEngineInternalPrimitiveMorphInfo* sub; virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo(); };
CEngineInternalPrimitiveMorphInfo* CEngineInternalPrimitiveMorphedAnimatedMesh::GetMorphInfo() { return (CEngineInternalPrimitiveMorphInfo*)&this->sub; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?GetMorphInfo@CEngineInternalPrimitiveMorphedAnimatedMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ); evidence: RTTI vtable slot + PDB name set.
