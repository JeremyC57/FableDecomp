// _global::CopyBackward_SElement20_0085d870(SElement20*, SElement20*, SElement20*, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over 20-byte POD elements, returns the moved-back result
// Leaf: ??$__copy_backward@PAVCMapwhoLevelInfo@NThingMap@@PAV12@H@std@@YIPAVCMapwhoLevelInfo@NThingMap@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085D870, length 89 bytes. No callees.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall:
// first in ecx, last in edx, result + the two tag arguments on the stack, `ret 0Ch`). The signed element count
// (last - first) / 20 is computed once with the reciprocal multiply, both pointers step back one element per
// iteration and the 20-byte trivially copyable element is moved as an inline dword block (ebx as the shuttle
// register, edx/edi as the per-element source/destination). The manifest label
// (`_Move_backward<pair<unsigned __int64, CPersistInfo>*>`) is propagated across byte-identical bodies of
// different element sizes, so the element is modelled as an opaque 20-byte record (same shape as the landed
// 0x00ADAB20).
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
typedef NThingMap::CMapwhoLevelInfo TLevelInfo;
template TLevelInfo* __fastcall std::__copy_backward(TLevelInfo*, TLevelInfo*, TLevelInfo*, const std::random_access_iterator_tag&, int*);
