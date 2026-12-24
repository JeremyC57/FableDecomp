// std::__uninitialized_fill_n(pair<unsigned long, C3DHelperPoint>* first, unsigned int n, const pair<unsigned long, C3DHelperPoint>& x, const __false_type&) -- copy-construct n copies of x into raw storage at first, return the end of the copies
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@KVC3DHelperPoint@@@std@@IU12@@std@@YIPAU?$pair@KVC3DHelperPoint@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32020, 61 bytes (+ int3 padding), `ret 8` (__fastcall: first in ecx, n in
//   edx, x and the tag reference on the stack). No callees.
// Identity: the vector<pair<unsigned long, C3DHelperPoint> > fill helper called by its _M_insert_overflow 0x00A33D90; the
//   catalog's "fill<C3DAnimationStateAlpha*,C3DAnimationStateAlpha>" is propagated. Element: the 20-byte helper-point
//   table entry of C3DMeshStats (the family of __unguarded_linear_insert 0x00A31280 / __linear_insert 0x00A33780).
// Shape: STLport `for (; n > 0; --n, ++cur) _Construct(&*cur, x); return cur;` with an unsigned size (`jbe`), placement
//   new's null test, and the pair's memberwise copy (key + four words; STLport's explicit pair copy constructor over a
//   second with a memberwise user copy constructor, the landed 0x00A33780 model) through a strength-reduced second
//   pointer (`lea esi,[eax+0Ch]`).
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<unsigned long, C3DHelperPoint> Entry;
template Entry* __fastcall std::__uninitialized_fill_n(Entry*, unsigned int, const Entry&, const std::__false_type&);
