// _global::CopyBackward_SVectorPair18_0051c710(SVectorPair18* first, SVectorPair18* last, SVectorPair18* result, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over 24-byte records of two 12-byte vectors: counted backward copy, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051C710, length 79 bytes (+ int3 padding), `ret 0Ch`.
// Callees: operator= @ 0x00515320 (catalog "std::vector<C2DLineF>::operator=") on +0, operator= @ 0x0051BCD0 on +0xC.
// Shape: SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)` -- `for (n = last - first;
// n > 0; --n) *--result = *--last;`, the moved-back result returned (landed 0x00517430 family). /Gr TU (__fastcall: first
// in ecx, last in edx, result + the two tags on the stack, `ret 0Ch`). The element's implicit operator= is inlined
// memberwise: two out-of-line vector assignments, `push esi ; mov ecx,edi` for the first, `lea` of both +0xC members for the second.
// Label correction: the catalog's `_Copy_backward<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*>` is propagated; member names are descriptive.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0051c710 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??$__copy_backward@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@H@std@@YIPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_C2DLINEF_NAVIGATION_COPY_PASS33
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {template Layer* __fastcall __copy_backward(Layer*,Layer*,Layer*,const random_access_iterator_tag&,int*);}
