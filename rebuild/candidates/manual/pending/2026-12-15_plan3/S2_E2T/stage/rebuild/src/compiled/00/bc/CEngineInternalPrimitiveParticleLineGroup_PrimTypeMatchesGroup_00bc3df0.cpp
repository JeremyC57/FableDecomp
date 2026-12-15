// Leaf: ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleLineGroup@@UAE_NJ@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveParticleLineGroup); the local model
//   declares it public virtual, taking long (the EEnginePrimitiveType value) (the model has no data members, so nothing moves).
struct CEngineInternalPrimitiveParticleLineGroup { virtual bool PrimTypeMatchesGroup(long t); };
bool CEngineInternalPrimitiveParticleLineGroup::PrimTypeMatchesGroup(long t){ return t == 21; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleLineGroup@@UAE_NJ@Z); evidence: RTTI vtable slot + PDB name set.
