// std::__unguarded_linear_insert(pair<unsigned long, CAnimationEntry>* last, pair<unsigned long, CAnimationEntry> val, CKeyPairCompareLess<unsigned long, CAnimationEntry> comp) -- STLport insertion step for the CRC-keyed animation entries: shift greater entries up one slot until val's place, then store it
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KVCAnimationEntry@@@std@@U12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@U10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E10B0, 186 bytes (+ padding to 192), `ret 18h` (__fastcall /Gr algorithm TU: last in ecx ->
//   esi, the 20-byte val by value and the empty comparator on the stack). No direct callees (the component map's
//   virtual slot 1 on the last reference).
// Instantiation: the CVectorMap<unsigned long, CAnimationEntry> (CAnimationSet::Anims) sort of the animation TU
//   (called by __linear_insert 0x005E2770).
// Shape: STLport `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; } *last = val;`
//   -- the val key stays in ebp (unsigned `jae`/`jb`), both assignments are the pair's implicit operator= INLINED
//   (four dwords, then the counted pointer's self test / release + zero store / adopt + count bump; the moving copy
//   reads through a second induction pointer at next+0x10), and val's own pointer is released at the end.
// Label correction: catalogued as `_Move<CPhysicsMeshInfo*,CPhysicsMeshInfo*>` (propagated).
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
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> TAnimationEntryLess;

namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_linear_insert(_RandomAccessIter last, _Tp val, _Compare comp)
{
    _RandomAccessIter next = last;
    --next;
    while (comp(val, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}
template void __fastcall __unguarded_linear_insert(SAnimationEntryPair*, SAnimationEntryPair, TAnimationEntryLess);
}
