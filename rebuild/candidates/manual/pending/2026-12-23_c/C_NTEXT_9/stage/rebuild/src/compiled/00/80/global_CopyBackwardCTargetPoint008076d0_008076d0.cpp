// std::__copy_backward(CTargetPoint* first, CTargetPoint* last, CTargetPoint* result, const random_access_iterator_tag&, int*) -- STLport __copy_backward over 28-byte NPlayerTargeting::CTargetPoint, returns the moved-back result
// Leaf: ??$__copy_backward@PAVCTargetPoint@NPlayerTargeting@@PAV12@H@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008076D0, length 136 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in ecx,
// last in edx, result + the two tag arguments on the stack, `ret 0Ch`): `for (n = last - first; n > 0; --n) *--result = *--last;`
// with the signed count computed once; the moved-back result is returned.
// Types (Ego_r.pdb, the manifest label is right): NPlayerTargeting::CTargetPoint (28 bytes) = PThing
// CIntelligentPointer<CThing> +0, Index +8, TargetingPosition C3DVector +0xC, FrameRejected +0x18. The count
// (0x92492493 multiply + add + `sar 4` = / 28) lives in the dead `result` argument slot; the assignment is inlined
// per element: SetPItem(src.GetPItem()), Index, the C3DVector through its IMPLICIT assignment (re-addressed in
// ecx/edx) and FrameRejected, with src/src+0xC/dst/dst+0xC stepped back by 0x1C. Backward twin of the landed
// __copy 0x00806EA0 (same model).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
using NPlayerTargeting::CTargetPoint;
template CTargetPoint* __fastcall std::__copy_backward(CTargetPoint*, CTargetPoint*, CTargetPoint*, const std::random_access_iterator_tag&, int*);
