// std::__unguarded_partition(pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* first, pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* last, pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > pivot, CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > comp) -- STLport quicksort partition of anim-component map entries around a by-value pivot (signed key order); returns the cut
// Leaf: ??$__unguarded_partition@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@U12@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E19D0, 94 bytes, `ret 0Ch` (__fastcall /Gr algorithm TU: first in ecx ->
//   esi, last in edx -> edi, the 8-byte pivot by value and the empty comparator on the stack).
// Callees: 0x005E0760 swap (out of line here, unlike the CCharString partition 0x005E0650), the pivot's pointee virtual
//   slot 1 on the last reference.
// Instantiation: the CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > sort of the anim-component TU
//   (called by __introsort_loop 0x005E37D0).
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }` -- the pivot key is loaded once into ebx
//   (`cmp [esi],ebx ; jge` = signed enum compare), the loops are rotated with the step folded into the reload, and the
//   by-value pivot's counted pointer is released before the return (no zero store: the slot dies).
// Label correction: catalogued as `QuickSort_Partition_8Byte`; the body is STLport `__unguarded_partition`.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CVectorMap.h"
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > TElem;
namespace std { template <> void __fastcall swap<TElem>(TElem& a, TElem& b); }   // 0x005E0760
template TElem* FABLE_STLP_FASTCALL std::__unguarded_partition(TElem*, TElem*, TElem, CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >);
