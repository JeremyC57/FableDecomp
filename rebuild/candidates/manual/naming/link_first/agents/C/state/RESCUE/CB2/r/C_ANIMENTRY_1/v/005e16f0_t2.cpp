// _global::UninitCopy_PairULongAnimationEntry_005e16f0(const std::pair<unsigned long,CAnimationEntry>* first, const std::pair<unsigned long,CAnimationEntry>* last, std::pair<unsigned long,CAnimationEntry>* result, const __false_type&) -- STLport __uninitialized_copy over CAnimationSet's 20-byte {key, CAnimationEntry} map elements: placement-copy, add-ref'ing each entry's component map
// Leaf: ??$__uninitialized_copy@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E16F0, length 76 bytes (+ int3 padding), `ret 8`.
// Callers: 12 vector/CArray helpers of the CVectorMap<unsigned long, CAnimationEntry> TU (e.g. the allocate-and-copy
// @ 0x005E17C0: `malloc(n * 20)`, then this call with `lea` of a dead slot as the tag reference).
// Layout: the element of CAnimationSet::Anims (landed pair<unsigned long, CAnimationEntry>::operator= @ 0x005E0E20):
// first +0x00, then the PDB CAnimationEntry (BankIndex +0x04, AnimName +0x08, GroupName +0x0C, Components +0x10, an
// intrusive CIVCountedPointer whose pointee keeps the count at +4).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` (`__fastcall`: first in ecx, last in
// edx, result + the tag reference on the stack). Placement new (null test on the destination) of the pair's implicit copy
// constructor: the key, BankIndex, the two CDefStrings, then the counted pointer's copy (`p = o.p ; if (p) ++p->count`,
// `test ebx,ebx ; mov [edi+4],ebx ; je ; inc [ebx+4]`). The result (eax throughout) is returned.
// Label correction: the catalog's `_Copy_impl<NPlayerTargeting::CTargetPoint*,...>` is propagated.
// B_SH_ANIMENTRY (2026-12-22): renamed to std::__uninitialized_copy over pair<unsigned long, CAnimationEntry>* and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template CEntryPair* __fastcall std::__uninitialized_copy<CEntryPair*, CEntryPair*>(CEntryPair*, CEntryPair*, CEntryPair*, const std::__false_type&);
