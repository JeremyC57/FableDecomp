// std::__copy(CAnimationEntryPair* first, CAnimationEntryPair* last, CAnimationEntryPair* result, const random_access_iterator_tag&, int*) -- STLport random-access copy of (CRC, CAnimationEntry) pairs: assign [first, last) onto result and return the end of the output
// Leaf: ??$__copy@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@H@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E18B0, length 148 bytes (+ int3 padding), `ret 0Ch`.
// Identity / label correction: the catalog label `_Sort_heap<pair<unsigned long,CAnimationEntry>*,...>` is
// propagated; the bytes are not a heap sort (no pop/adjust callee, no comparator). They are STLport's
// `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)`: __fastcall first/last in ecx/edx,
// result, the tag reference and the Distance* on the stack (`ret 0Ch`), the count `(last - first) / 0x14`
// (0x66666667 / sar 3) driving `for (n = last - first; n > 0; --n) { *result = *first; ++first; ++result; }`
// (the count lives in the dead tag slot) and `result` returned in eax (also on the n <= 0 path).
// Callees: the component map's virtual destroy (vtable slot 1) when its reference count (+4) drops to zero.
// Shape: the pair's implicit copy assignment inline -- the key, BankIndex, the two one-word CDefStrings, then the
// intrusive pointer's operator= (self test, release, null store, store, count bump); VC7.1 keeps second induction
// registers at the Components members (`lea esi,[ebp+10h]` / `lea edi,[ebx+10h]`). The element is std::fill's
// 0x005E1820 (Ego_r.pdb CAnimationEntry).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes
template CEntryPair* __fastcall std::__copy(CEntryPair*, CEntryPair*, CEntryPair*, const std::random_access_iterator_tag&, int*);
