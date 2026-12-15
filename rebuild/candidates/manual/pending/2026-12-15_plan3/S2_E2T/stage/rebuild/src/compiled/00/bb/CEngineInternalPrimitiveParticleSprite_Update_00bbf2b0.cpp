// Leaf: ?Update@CEngineInternalPrimitiveParticleSprite@@UAEXABVCEnginePrimitive@@K@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveParticleSprite); the local model
//   declares it public virtual, taking const CEnginePrimitive&, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
struct V { int x,y,z; };
#include "engine/CEnginePrimitive.h"   // the PDB parameter type (0xC bytes, no vptr); P is the derived primitive the body reads
struct P : CEnginePrimitive { unsigned long fc; V v10; unsigned long f1c,f20,f24,f28; };
struct CEngineInternalPrimitiveParticleSprite { char a[0x8]; unsigned long fc; char b[0x48-0x10]; V v48; unsigned long f54,f58,f5c,f60,f64; virtual void Update(const CEnginePrimitive& primitive, unsigned long k); };
void CEngineInternalPrimitiveParticleSprite::Update(const CEnginePrimitive& base, unsigned long k){ const P& primitive = static_cast<const P&>(base); this->fc=k; this->v48=primitive.v10; this->f54=primitive.f1c; this->f58=primitive.f20; this->f5c=primitive.f24; this->f60=primitive.f28; this->f64=primitive.fc; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Update@CEngineInternalPrimitiveParticleSprite@@UAEXABVCEnginePrimitive@@K@Z); evidence: RTTI vtable slot + PDB name set.
