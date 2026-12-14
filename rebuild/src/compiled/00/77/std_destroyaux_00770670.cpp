// std::__destroy_aux(SValueVector* first, SValueVector* last, const __false_type&) -- destroy a range of 12-byte vectors of plain words (free each block)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770670, length 43 bytes, `ret 4`.
// Element: a 12-byte STLport vector of trivially destructible values: destroying it frees a non-null block. The
// value type is not established (its only caller is the inline clear at 0x007898CC, landed as
// CActiveFile::OnReadFinished with a stand-in model): descriptive names.
// Callees: free @ 0x00BFEA14.
// Shape: STLport 4.x `__destroy_aux(first, last, const __false_type&)` from a /Gr TU (`__fastcall`: first in ecx, last
// in edx, the empty tag reference on the stack, `ret 4`): `for (; first != last; ++first) _Destroy(&*first);` with the
// element's implicit destructor inlined.
// Label correction: the catalog's `_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int,allocator<unsigned int> > >,
// unsigned int*,allocator<unsigned int> >` is a Dinkumware name propagated over all 40 rows of this chunk; retail's STL
// is STLport 4.x and the `ret 4` (no destination), the element stride and the inline destructor calls name this body.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/00770670 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__destroy_aux@PAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@std@@YIXPAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@0@0ABU__false_type@0@@Z
// Descriptive: one-source:caller. The original 35-byte nested-vector destructor forwards its two bounds to this 43-byte STLport destruction specialization. A second 43-byte copy appears in the corrected 00770950 object.
// Flags: /Gr
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
typedef std::pair<C3DVector, C3DVector> PointPair;
typedef std::vector<PointPair> Trail;
typedef std::vector<Trail> TrailLists;

template void FABLE_FASTCALL std::__destroy_aux(Trail*, Trail*, const std::__false_type&);
