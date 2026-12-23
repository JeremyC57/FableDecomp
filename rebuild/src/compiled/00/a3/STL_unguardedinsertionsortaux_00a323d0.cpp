// std::__unguarded_insertion_sort_aux(pair<unsigned long, C3DDummyObject>* first, pair<unsigned long, C3DDummyObject>* last, pair<unsigned long, C3DDummyObject>*, CKeyPairCompareLess comp) -- insertion-sort pass with no lower-bound test over the dummy-object table, each entry sifted down by its unsigned key
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@KVC3DDummyObject@@@std@@U12@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@00V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A323D0, 98 bytes (+ int3 padding), `ret 8` (__fastcall: first in ecx, last
//   in edx, the value-type tag pointer and the empty comparator on the stack). No callees.
// Identity: the __final_insertion_sort tail of the C3DMeshStats dummy-object sort (the 0x38-byte family of
//   __unguarded_linear_insert 0x00A31320 / __linear_insert 0x00A33800); the catalog's "_Fill<CHeroMarriageInfo*,...>" is
//   propagated.
// Shape: the landed 0x007588A0 template: `for (i = first; i != last; ++i) __unguarded_linear_insert(i, T(*i), comp)` with
//   the linear insert inlined -- the by-value T(*i) built in the frame by STLport's pair copy constructor (key dword, then
//   the 52-byte C3DDummyObject as `rep movsd` x13), the shifts and the final store the implicit 14-dword assignment, the
//   key compare unsigned (`jae`/`jb`) with the key in ebp.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template void __fastcall std::__unguarded_insertion_sort_aux(TElem*, TElem*, TElem*, TLess);
