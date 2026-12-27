// _global::CopyBackward_PairULongAnimationEntry_005e0e70(PairULongAnimationEntry*, PairULongAnimationEntry*, PairULongAnimationEntry*, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over pair<unsigned long, CAnimationEntry>, returns the moved-back result
// Leaf: ??$__copy_backward@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@H@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0E70, length 144 bytes.
// Callees: the shared component map's virtual slot 1 (+0x04, destroy on the last reference); no direct calls.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in ecx,
// last in edx, result + the two tag arguments on the stack, `ret 0Ch`): `for (n = last - first; n > 0; --n) *--result = *--last;`
// with the signed count computed once; the moved-back result is returned.
// Element (the manifest label is right; 20 bytes, 0x66666667 multiply + `sar 3`): Ego_r.pdb CAnimationEntry (16) =
// { long BankIndex; CDefString AnimName; CDefString GroupName; CIVCountedPointer<CAnimComponentMap> Components }.
// The implicit operator= moves the key, BankIndex and the two one-word CDefStrings, then runs the inlined intrusive
// CIVCountedPointer::operator=: when the pointers differ, release the old object (`dec [obj+4]`, virtual slot 1 at
// zero, store 0), adopt the source's pointer and add a reference. The count lives in the dead `result` argument
// slot; the strength-reduced src+0x10/dst+0x10 pointer pair addresses the counted pointer.
// B_SH_ANIMENTRY (2026-12-22): renamed to std::__copy_backward over pair<unsigned long, CAnimationEntry>* and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template CEntryPair* __fastcall std::__copy_backward<CEntryPair*, CEntryPair*, int>(CEntryPair*, CEntryPair*, CEntryPair*, const std::random_access_iterator_tag&, int*);
