// Leaf: ?Update@CEngineInternalPrimitive2DText@@UAEXABVCEnginePrimitive@@K@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitive2DText); the local model
//   declares it public virtual, taking const CEnginePrimitive&, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
// Naming (NF129, 2026-11-20, q4933): the 4-byte member at +0x60 (and the primitive's at +0x24) is a CWideString: the call is
//   CWideString::operator=(const CWideString&) 0x0099B7D0 (Ego_r.pdb / FableWin.pdb ??4CWideString@@QAEABV0@ABV0@@Z; fable_string.h), so the
//   stand-in `struct Sub { void M(void*); }` is replaced by the shared CWideString (in place: same offsets).
#include "fable_string.h"
struct V { int x,y,z; };
#include "engine/CEnginePrimitive.h"   // the PDB parameter type (0xC bytes, no vptr); P is the derived primitive the body reads
struct P : CEnginePrimitive { V vc; int f18,f1c,f20; CWideString f24; int f28; };
struct CEngineInternalPrimitive2DText { char a[0x8]; unsigned long fc; char b[0x48-0x10]; V v48; int f54,f58; char c[0x60-0x5c]; CWideString sub60; int f64,f68; virtual void Update(const CEnginePrimitive& primitive, unsigned long k); };
void CEngineInternalPrimitive2DText::Update(const CEnginePrimitive& primitive, unsigned long k){ const P& p = static_cast<const P&>(primitive); this->fc=k; this->v48=p.vc; this->f54=p.f1c; this->f58=p.f20; this->f68=p.f18; this->sub60 = p.f24; this->f64=p.f28; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Update@CEngineInternalPrimitive2DText@@UAEXABVCEnginePrimitive@@K@Z); evidence: RTTI vtable slot + PDB name set.
