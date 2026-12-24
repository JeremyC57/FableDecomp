// _global::Copy_CTargetPoint_00806ea0(const CTargetPoint* first, const CTargetPoint* last, CTargetPoint* result, const random_access_iterator_tag&, int*) -- STLport __copy<NPlayerTargeting::CTargetPoint*>: counted forward assignment of 28-byte target points, returns the advanced result
// Leaf: ??$__copy@PBVCTargetPoint@NPlayerTargeting@@PAV12@H@std@@YIPAVCTargetPoint@NPlayerTargeting@@PBV12@0PAV12@ABUrandom_access_iterator_tag@0@PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00806EA0, length 135 bytes (+ int3 padding), `ret 0Ch`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Types (Ego_r.pdb): NPlayerTargeting::CTargetPoint (28 bytes) = PThing CIntelligentPointer<CThing> +0, Index +8,
//   TargetingPosition C3DVector +0xC, FrameRejected +0x18 (the model of the landed __linear_insert @ 0x0080AA60).
// Shape: STLport 4.x `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)` -- the signed count
// `last - first` (imul 0x92492493 ; add ; sar 4 = /28) computed once and kept in the dead `result` argument slot
// (`mov [esp+14h],eax ; ... dec eax`), then CTargetPoint's assignment inlined per element: SetPItem(src.GetPItem()),
// Index, the C3DVector through its IMPLICIT assignment (both sides re-addressed in ecx/edx: `mov ecx,esi ; mov edx,edi`)
// and FrameRejected, the four pointers (src, src+0xC, dst, dst+0xC) stepped by 0x1c. The advanced result is returned.
// /Gr algorithm TU: __fastcall, first in ecx, last in edx, result + the tag reference + the null distance pointer on the stack.
// Label: the catalog's `_Copy_impl<NPlayerTargeting::CTargetPoint*,...>` names the element correctly; byte-identical to 0x00806E10 (a second
// copy of the same instantiation in another object; this link does not fold identical COMDATs).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
typedef NPlayerTargeting::CTargetPoint TTargetPoint;
template TTargetPoint* __fastcall std::__copy(const TTargetPoint*, const TTargetPoint*, TTargetPoint*, const std::random_access_iterator_tag&, int*);
