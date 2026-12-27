// std::__unguarded_partition(pair<unsigned long, CAnimationEntry>* first, pair<unsigned long, CAnimationEntry>* last, pair<unsigned long, CAnimationEntry> pivot, CKeyPairCompareLess<unsigned long, CAnimationEntry> comp) -- STLport quicksort partition of the CRC-keyed animation entries around a by-value pivot (unsigned key order); returns the cut
// Leaf: ??$__unguarded_partition@PAU?$pair@KVCAnimationEntry@@@std@@U12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E2100, 94 bytes, `ret 18h` (__fastcall /Gr algorithm TU: first in ecx ->
//   esi, last in edx -> edi, the 20-byte pivot by value and the empty comparator on the stack).
// Callees: 0x005E1020 swap (out of line), the pivot's component map virtual slot 1 on the last reference.
// Instantiation: the CVectorMap<unsigned long, CAnimationEntry> (CAnimationSet::Anims) sort of the animation TU.
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }` -- the pivot key in ebx (`jae`/`jb` =
//   unsigned CRC compare), rotated loops, and the by-value pivot's counted pointer released before the return.
// Label correction: catalogued as `QuickSort_Partition_20Byte`; the body is STLport `__unguarded_partition`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> TAnimationEntryLess;
namespace std {
template <> void swap(SAnimationEntryPair&, SAnimationEntryPair&);   // 0x005E1020 (out of line; /Gr)
}
template SAnimationEntryPair* __fastcall std::__unguarded_partition(SAnimationEntryPair*, SAnimationEntryPair*, SAnimationEntryPair, TAnimationEntryLess);
