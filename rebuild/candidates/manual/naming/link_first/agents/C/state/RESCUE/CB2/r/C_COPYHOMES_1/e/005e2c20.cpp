// std::vector::_M_range_insert(iterator position, const value_type* first, const value_type* last, const forward_iterator_tag&) -- STLport range insert into the animation bank's vector<pair<unsigned long, CAnimationEntry> >: shift the tail in place when the spare capacity suffices, else reallocate to old + max(old, n) and copy head, range and tail
// Leaf: ??$_M_range_insert@PAU?$pair@KVCAnimationEntry@@@std@@@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXPAU?$pair@KVCAnimationEntry@@@1@00ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E2C20, 480 bytes (0x1E0), thiscall `ret 10h`.
// Identity: the 20-byte element (`imul 66666667h ; sar 3`) is pair<unsigned long, CAnimationEntry> (Ego_r.pdb
//   CAnimationEntry {long BankIndex; CDefString AnimName; CDefString GroupName; CIVCountedPointer<CAnimComponentMap>
//   Components}) -- the element of the landed CArray<pair<unsigned long, CAnimationEntry> >::DeallocateMemory
//   0x005E3170, whose helpers this body shares. Callers: the vector's insert(pos, first, last) 0x005E3458 (tail
//   jump), 0x005E3734, 0x005E3990. The catalog label "std_Vector_InsertRange" is descriptive.
// Callees: __uninitialized_copy 0x005E16F0 (five sites), __copy_backward(..., const random_access_iterator_tag&, int*)
//   0x005E0E70, __copy(..., const random_access_iterator_tag&, int*) 0x005E18B0 (twice), malloc 0x00BFEA0E (inline
//   allocate), __destroy_aux 0x00454404 (a folded COMDAT; the inline _M_clear), free 0x00BFEA14 -- all helpers
//   __fastcall; same-TU noinline stand-ins here.
// Shape: STLport 4.6 `_M_range_insert(pos, first, last, const forward_iterator_tag&)` verbatim (distance = last -
//   first, the `elems_after > n` and `<= n` in-place arms, the growth arm with const-reference max). With same-TU
//   noinline bodies for the four helpers every `__false_type()` / `random_access_iterator_tag()` temporary is homed
//   in the first argument slot (although first is still read later), copy() reaching __copy through the inline
//   __copy_ptrs with the `(int*)0` distance pushed first, as retail.
// B_SH_ANIMENTRY (2026-12-22): renamed to vector<pair<unsigned long, CAnimationEntry> >::_M_range_insert<pair<unsigned long, CAnimationEntry>*> and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone. The STLport helpers are called under the home rows' own names.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#include "rebuild_abi.h"   // at global scope: the DECL opt-in includes it inside namespace std
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"

template void std::vector<std::pair<unsigned long, CAnimationEntry> >::_M_range_insert(std::pair<unsigned long, CAnimationEntry>*,
    std::pair<unsigned long, CAnimationEntry>*, std::pair<unsigned long, CAnimationEntry>*, const std::forward_iterator_tag&);
