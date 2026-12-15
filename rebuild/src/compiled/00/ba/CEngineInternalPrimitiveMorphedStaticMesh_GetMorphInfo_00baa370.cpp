// Leaf: ?GetMorphInfo@CEngineInternalPrimitiveMorphedStaticMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveMorphedStaticMesh); the local model
//   declares it public virtual, returning CEngineInternalPrimitiveMorphInfo*, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class CEngineInternalPrimitiveMorphInfo;
struct CEngineInternalPrimitiveMorphedStaticMesh { char pad[0xa8]; CEngineInternalPrimitiveMorphInfo* sub; virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo(); };
CEngineInternalPrimitiveMorphInfo* CEngineInternalPrimitiveMorphedStaticMesh::GetMorphInfo() { return (CEngineInternalPrimitiveMorphInfo*)&this->sub; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?GetMorphInfo@CEngineInternalPrimitiveMorphedStaticMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ); evidence: RTTI vtable slot + PDB name set.
