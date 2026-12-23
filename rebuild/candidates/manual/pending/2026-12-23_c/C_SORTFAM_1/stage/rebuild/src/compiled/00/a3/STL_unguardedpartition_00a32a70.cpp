// std::__unguarded_partition(pair<unsigned long, C3DDummyObject>* first, pair<unsigned long, C3DDummyObject>* last, pair<unsigned long, C3DDummyObject> pivot, CKeyPairCompareLess comp) -- quicksort partition step of the dummy-object table around the pivot's key: advance from both ends, swap out-of-place pairs, return the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@KVC3DDummyObject@@@std@@U12@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIPAU?$pair@KVC3DDummyObject@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32A70, 109 bytes (+ int3 padding), `ret 3Ch` (__fastcall: first in ecx,
//   last in edx, the 0x38-byte pivot and the empty comparator on the stack). No callees.
// Identity: the __introsort_loop partition of the C3DMeshStats dummy-object sort (0x38-byte family of 0x00A31320 /
//   0x00A33800); the catalog's "partition_swap_14uint" is descriptive.
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }` -- the pivot key kept in ebx (unsigned
//   `jae`/`jb`), __iter_swap's `T tmp = *a` built by STLport's pair copy constructor (key, then `rep movsd` x13) into the
//   pivot's own argument slot (its second is never read), the two assignments implicit 14-dword copies.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template TElem* __fastcall std::__unguarded_partition(TElem*, TElem*, TElem, TLess);
