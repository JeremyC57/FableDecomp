// CTCAnimationComplex::~CTCAnimationComplex() -- delete the owned animate-thing, then the CTCBase base destructor
// Leaf: ??1CTCAnimationComplex@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B5B0, 42 bytes, thiscall, tail `jmp ~CTCBase`.
// Identity (proven): stores vtable 0x012650A4 (RTTI .?AVCTCAnimationComplex@@, rtti-vtables.tsv) first; Ego_r.pdb
//   ??1CTCAnimationComplex@@UAE@XZ sits at 0x0057A580 between OnCreate 0x0057A4A0 (0xE0 bytes) and GetClassTypeName
//   0x0057A5B0, and retail's OnCreate is vtable slot 4 = 0x0070B4D0 (+0xE0 = this row) with slot 22 at 0x0070B5E0 (+0x30, the
//   donor's dtor size). No callers: the slot-0 `??_G` 0x0070BB80 inlines this body; the out-of-line `??1` is the virtual
//   destructor's own COMDAT. The catalog label "~CAInputProcess" is propagated (the real one is 0x00A0D3D0).
// Callees: CAnimateThing::~CAnimateThing 0x0070BA90 (non-polymorphic, so `delete` is dtor + operator delete),
//   operator delete 0x00BFE9BC, CTCBase::~CTCBase 0x00686830.
// Shape: `if (PAnimation) delete PAnimation;` -- the pointer is loaded before the vtable store (scheduling); no zero store.
// Layout: CTCBase (vptr +0, ParentThing +4, ToBeRemoved +8, IsInGlobalUpdateTCs +9), PAnimation +0x0C (Ego_r.pdb, sizeof 0x10).
// TU: the file of the constructor 0x0070B3F0 defines the destructor too; that file is included with no code of its own.
#include "../src/compiled/00/70/CTCAnimationComplex_CTCAnimationComplex_0070b3f0.cpp"
