// std::vector<std::pair<unsigned long, unsigned long> >::vector(unsigned int count) -- vector(n) of 8-byte pairs: the three pointers nulled, count elements allocated (none for zero), finish / end-of-storage set, then every element default-constructed in place (both words zero)
// Leaf: ??0?$vector@U?$pair@KK@std@@V?$allocator@U?$pair@KK@std@@@2@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B620, length 90 bytes.
// Callees: malloc @ 0x00BFEA0E (`__cdecl`, result kept: `add esp,4`).
// The manifest label "CSimpleMemoryPool::New<C3DAnimationSequence>" is propagated: `this` is the vector itself (three
// words). Same _Vector_base(n) head as 0x009D2AF0, but the elements are DEFAULT-constructed (`new (p) T`), not copied
// from a T() value.
// Shape: STLport's real structure is needed -- _Vector_base(n, allocator_type()) with the end-of-storage pointer in an
// _STLP_alloc_proxy over the EMPTY allocator (a plain three-pointer class schedules `mov esi,ecx` after the count test);
// one zero register (ebx, saved) serves the base's null initialisers, the count compares (`cmp edi,ebx`), the
// placement-new null test and both element words; the loop head is aligned (`lea ebx,[ebx]` filler).
// B_STRONG_21 (2026-12-22): renamed from the made-up CSTLportVector<SLinkPair> to vector<pair<unsigned long, unsigned long> >::vector(unsigned int), an explicit instantiation of the shared STLport constructor.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
template std::vector<std::pair<unsigned long, unsigned long>, std::allocator<std::pair<unsigned long, unsigned long> > >::vector(unsigned int);
