// Leaf: ?Update@CEngineInternalPrimitiveParticleSpriteGroup@@UAEXABVCEnginePrimitive@@K@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveParticleSpriteGroup); the local model
//   declares it public virtual, taking const CEnginePrimitive&, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
#include "engine/CEnginePrimitive.h"   // the PDB parameter type (0xC bytes, no vptr); P is the derived primitive the body reads
struct P : CEnginePrimitive { unsigned long fc; unsigned short f10; char _[2]; unsigned long f14; unsigned long f18; };
struct CEngineInternalPrimitiveParticleSpriteGroup { char a[0x8]; unsigned long fc; char b[0xac-0x10]; unsigned long fac; unsigned short fb0; char c[2]; unsigned long fb4; unsigned long fb8; virtual void Update(const CEnginePrimitive& primitive, unsigned long k); };
void CEngineInternalPrimitiveParticleSpriteGroup::Update(const CEnginePrimitive& base, unsigned long k){ const P& primitive = static_cast<const P&>(base); this->fc=k; this->fac=primitive.fc; this->fb0=primitive.f10; this->fb4=primitive.f14; this->fb8=primitive.f18; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Update@CEngineInternalPrimitiveParticleSpriteGroup@@UAEXABVCEnginePrimitive@@K@Z); evidence: RTTI vtable slot + PDB name set.
