// std::swap(pair<unsigned long, CAnimationEntry>& a, pair<unsigned long, CAnimationEntry>& b) -- STLport swap of two CRC-keyed animation entries through a counted temporary
// Leaf: ??$swap@U?$pair@KVCAnimationEntry@@@std@@@std@@YIXAAU?$pair@KVCAnimationEntry@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E1020, 132 bytes (+ padding to 144), plain `ret` (__fastcall /Gr algorithm TU: a in ecx,
//   b in edx -> esi).
// Callees: 0x005E0E20 pair<unsigned long, CAnimationEntry>::operator= (landed) for `a = b`; the component map's virtual
//   slot 1 (the temporary's final release tail-jumps into it).
// Instantiation: the CVectorMap<unsigned long, CAnimationEntry> (CAnimationSet::Anims) sort of the animation TU (called
//   by __unguarded_partition 0x005E2100 as iter_swap).
// Shape: STLport `_Tp tmp = a; a = b; b = tmp;` -- tmp lives in ebx/ebp/edi plus two spilled frame words (the explicit
//   pair copy ctor add-refs the pointee), VC7.1 calls the implicit pair operator= out of line for `a = b` and expands it
//   inline for `b = tmp` (four dword stores, then the counted pointer's self test / release + zero store / adopt), and
//   tmp's destructor releases without a zero store.
// Label correction: catalogued as `swap<CAnimationEntry>`; the element is pair<unsigned long, CAnimationEntry>.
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
template void std::swap(SAnimationEntryPair&, SAnimationEntryPair&);
