// std::__uninitialized_fill_n(NPlayerTargeting::CTargetPoint* first, unsigned int n, const NPlayerTargeting::CTargetPoint& x, const __false_type&) -- STLport placement copy-construct n 28-byte records from x, return the end of the run
// Flags: /Gr
// Leaf: ??$__uninitialized_fill_n@PAVCTargetPoint@NPlayerTargeting@@IV12@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@IABV12@ABU__false_type@0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00806C80, 98 bytes, __fastcall (first in ecx, n in edx, &x and the empty
//   __false_type tag reference on the stack), `ret 8`.
// Identity: its only caller is 0x00809366 in the landed vector<NPlayerTargeting::CTargetPoint>::_M_insert_overflow 0x008092D0; reloc_bindings.tsv binds 0x00806C80 to exactly this symbol.
//   Element = Ego_r.pdb NPlayerTargeting::CTargetPoint (class) {CIntelligentPointer<CThing> PThing +0; Index +8; C3DVector TargetingPosition +0xC; FrameRejected +0x18}; implicit copy constructor, the record of the landed __uninitialized_copy 0x00806C00 and _M_insert_overflow 0x008092D0.
//   The catalog label "fill<C3DAnimationStateAlpha*,C3DAnimationStateAlpha>" is descriptive / propagated.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, GetPItem 0x00A01B50 (on x), SetPItem 0x00A01B90;
//   CIntelligentPointer<CThing> vtable 0x01238C6C (RTTI .?AV?$CIntelligentPointer@VCThing@@@@).
// Shape: STLport 4.6 _uninitialized.h verbatim (`cur = first; for (; n > 0; --n, ++cur) _Construct(&*cur, x); return cur;`,
//   unsigned size_t -> `test edx,edx ; jbe`), placement-new null test, the element's implicit copy: the intelligent pointer first (base ctor, vtable, Get/SetPItem), then Index, the vector and FrameRejected.
//   Register lever: the copy constructor of engine/CIntelligentPointer.h in its original chain (SetPointer(item.GetPointer())), which names
//   the item: retail's cur-in-ebx / x-in-edi assignment. The class table's deleting destructor is then 0x004A9710 (28 bytes) by itself;
//   the old local model with an inline empty destructor wrote a 36-byte one.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY                  // the copy constructor of the shared header, as in the home rows
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN   // of CIntelligentPointer<CThing> (0x004AA190, 0x004AA030)
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
namespace std {
template NPlayerTargeting::CTargetPoint* __fastcall __uninitialized_fill_n<NPlayerTargeting::CTargetPoint*, unsigned int, NPlayerTargeting::CTargetPoint>(
    NPlayerTargeting::CTargetPoint*, unsigned int, const NPlayerTargeting::CTargetPoint&, const __false_type&);
}