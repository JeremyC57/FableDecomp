// std::__introsort_loop(pair<unsigned long, CAnimationEntry>* first, pair<unsigned long, CAnimationEntry>* last, pair<unsigned long, CAnimationEntry>*, int depth_limit, CKeyPairCompareLess comp) -- STLport introsort recursion over CRC-keyed animation entries: median-of-three partition, recurse on the right part until ranges reach 16 entries; at depth zero fall back to partial_sort
// Leaf: ??$__introsort_loop@PAU?$pair@KVCAnimationEntry@@@std@@U12@HV?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@00HV?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E3B50, 265 bytes (+3 int3 padding), `ret 0Ch`. /Gr algorithm TU written as explicit
//   __fastcall: first in ecx, last in edx; the value-type pointer tag, the depth limit and the 4-byte empty comparator slot
//   on the stack.
// Callers: sort 0x005E3CD0 (landed; depth 2*lg(n)) and itself. Callees: __unguarded_partition 0x005E2100 (the pivot
//   T(__median(...)) passed by value: a 20-byte copy built in the argument area, add-ref inline), __partial_sort 0x005E3550
//   (behind the inline partial_sort). __median and the comparator are inlined here (unsigned `cmp`/`jae` on the keys).
// Element: CAnimationSet's Anims entry pair<unsigned long, CAnimationEntry> (Ego_r.pdb names
//   `CKeyPairCompareLess<unsigned long, CAnimationEntry>` sort helpers); CAnimationEntry as in the landed 0x005E36B0.
// Label: catalog "std_sort_IntrosortPartition20Byte" is descriptive; this is STLport 4.6 `__introsort_loop`.
// Shape: STLport 4.6 _algo.c verbatim, as the landed 0x00AF3AA0; the 20-byte divide is `imul 0x66666667 ; sar edx,3`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> TAnimationEntryLess;
template void __fastcall std::__introsort_loop(SAnimationEntryPair*, SAnimationEntryPair*, SAnimationEntryPair*, int, TAnimationEntryLess);
