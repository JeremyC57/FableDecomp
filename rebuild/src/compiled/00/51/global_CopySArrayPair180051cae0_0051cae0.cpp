// _global::Copy_SArrayPair18_0051cae0(const SArrayPair18_0051cae0* first, const SArrayPair18_0051cae0* last, SArrayPair18_0051cae0* result, const random_access_iterator_tag&, int*) -- STLport __copy<SArrayPair18_0051cae0*>: counted forward assignment of 24-byte elements, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051CAE0, length 79 bytes, `ret 0Ch`.
// Callees: SArray0C_00515320::operator= @ 0x00515320 (m_first); SArray0C_0051bcd0::operator= @ 0x0051BCD0 (m_second).
// Shape: STLport 4.x `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)` -- the signed element
// count `last - first` is computed once (imul 0x2aaaaaab ; sar 2 (/24)), then the element's implicit operator= inlined memberwise (each member with its own assignment is a `push src ; mov ecx,dst ; call`, a plain word a direct move),
// both pointers stepped by 0x18; the advanced result is returned (the untouched result for an empty range).
// /Gr algorithm TU: __fastcall, first in ecx, last in edx, result + the tag reference + the null distance pointer on
// the stack (callers push `0`, `lea` of a dead slot, result).
// Label correction: the catalog's `_Copy_impl<std::pair<CCharString,CCharString>*,...>` is propagated; the element is a pair of 12-byte vectors (0x00515320 is the landed std::vector<C2DLineF>::operator=, 0x0051BCD0 another vector assignment).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0051cae0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??$__copy@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@H@std@@YIPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
namespace std { template Layer* __fastcall __copy(Layer*,Layer*,Layer*,const random_access_iterator_tag&,int*); }
