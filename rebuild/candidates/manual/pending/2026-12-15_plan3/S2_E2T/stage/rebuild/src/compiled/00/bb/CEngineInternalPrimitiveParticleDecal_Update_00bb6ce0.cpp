// Leaf: ?Update@CEngineInternalPrimitiveParticleDecal@@UAEXABVCEnginePrimitive@@K@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveParticleDecal); the local model
//   declares it public virtual, taking const CEnginePrimitive&, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
struct V { int x,y,z; };
struct V6 { int m[6]; };
#include "engine/CEnginePrimitive.h"   // the PDB parameter type (0xC bytes, no vptr); P is the derived primitive the body reads
struct P : CEnginePrimitive { V vc; unsigned long f18,f1c,f20,f24; V6 blk28; };
struct CEngineInternalPrimitiveParticleDecal { char a[0x8]; unsigned long fc; char b[0x48-0x10]; V v48; unsigned long f54,f58,f5c,f60; V6 blk64; virtual void Update(const CEnginePrimitive& primitive, unsigned long k); };
void CEngineInternalPrimitiveParticleDecal::Update(const CEnginePrimitive& base, unsigned long k){ const P& primitive = static_cast<const P&>(base); this->fc=k; this->v48=primitive.vc; this->f54=primitive.f18; this->f58=primitive.f1c; this->f5c=primitive.f20; this->f60=primitive.f24; this->blk64=primitive.blk28; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Update@CEngineInternalPrimitiveParticleDecal@@UAEXABVCEnginePrimitive@@K@Z); evidence: RTTI vtable slot + PDB name set.
