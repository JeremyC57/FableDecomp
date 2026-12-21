// std::vector::_M_range_insert(pair* pos, pair* first, pair* last, const forward_iterator_tag&) -- (vector<pair<unsigned long, CDefClassBase::CSubDefInfo> >) STLport vector insert(pos, first, last) of 12-byte pairs: shift the tail in place when capacity allows, else reallocate to size + max(size, n) and copy prefix, range and suffix
// Leaf: ??$_M_range_insert@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@?$vector@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$allocator@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@2@@std@@QAEXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@1@00ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B5310, 464 bytes, thiscall `ret 10h` (pos, first, last, the tag reference).
//   Callers: 0x009B6818 (jmp), CArray<pair<unsigned long, CSubDefInfo> >::DeallocateUnusedMemory 0x009B79B0 (landed; it inserts
//   its own non-const begin()/end()) and 0x009B72C4. The catalog label "Vector_InsertRange_12byte" is descriptive.
// Callees: __uninitialized_copy<pair*, pair*>(first, last, result, const __false_type&) @ 0x009B2550 (`__fastcall`, `ret 8`),
//   __copy_backward<pair*, pair*, int> @ 0x009B18E0, __copy<pair*, pair*, int> @ 0x009B1620, malloc @ 0x00BFEA0E, free @ 0x00BFEA14.
// Iterator: pair* (STLport iterator), not const pair*: all six __uninitialized_copy calls (the in-place moves of pair* ranges and
//   the copies of [first, last)) go to the one <pair*, pair*> instance 0x009B2550, and copy(first, last, position) goes to the same
//   __copy 0x009B1620 that DeallocateMemory's erase uses; under /OPT:NOICF a const pair* range would be separate instances.
// Layout: the element is STLport `pair<unsigned long, CDefClassBase::CSubDefInfo>` (12 bytes: `0x2AAAAAAB ; sar 1`,
//   `lea [n+n*2] ; shl 2`); pair has a user copy constructor and a trivial destructor (no __destroy_aux call).
// Shape: STLport 4.6 member-template `_M_range_insert(pos, first, last, const forward_iterator_tag&)` from stlport/fable_containers.h
//   (FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT + _POINTER_RANGE: the random-access distance / advance inline, copy ending in the
//   random-access __copy), with the copy, copy_backward and uninitialized-copy helpers kept out of line as __fastcall COMDATs; the
//   explicit instantiation is the pick-any copy the caller 0x009B79B0 also emits (the define set of that row).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> TSubDefPair;
template void std::vector<TSubDefPair>::_M_range_insert<TSubDefPair*>(TSubDefPair*, TSubDefPair*, TSubDefPair*, const std::forward_iterator_tag&);
