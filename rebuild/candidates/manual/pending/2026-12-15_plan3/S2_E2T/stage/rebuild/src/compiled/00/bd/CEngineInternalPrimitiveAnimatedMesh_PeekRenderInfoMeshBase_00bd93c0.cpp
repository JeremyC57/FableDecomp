// Leaf: ?PeekRenderInfoMeshBase@CEngineInternalPrimitiveAnimatedMesh@@UBEPBVCEngineRenderInfoMeshBase@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveAnimatedMesh); the local model
//   declares it public virtual const, returning const CEngineRenderInfoMeshBase*, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class CEngineRenderInfoMeshBase;
struct CEngineInternalPrimitiveAnimatedMesh { char pad[0xdc]; CEngineRenderInfoMeshBase* sub; virtual const CEngineRenderInfoMeshBase* PeekRenderInfoMeshBase() const; };
const CEngineRenderInfoMeshBase* CEngineInternalPrimitiveAnimatedMesh::PeekRenderInfoMeshBase() const { return (const CEngineRenderInfoMeshBase*)&this->sub; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?PeekRenderInfoMeshBase@CEngineInternalPrimitiveAnimatedMesh@@UBEPBVCEngineRenderInfoMeshBase@@XZ); evidence: RTTI vtable slot + PDB name set.
