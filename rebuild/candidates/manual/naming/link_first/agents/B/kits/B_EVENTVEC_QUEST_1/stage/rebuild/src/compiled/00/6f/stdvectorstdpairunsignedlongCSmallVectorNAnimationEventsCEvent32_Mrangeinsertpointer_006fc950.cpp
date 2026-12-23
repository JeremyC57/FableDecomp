// std::vector<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent,32> > >::_M_range_insert<pointer>(iterator position, pointer first, pointer last, const forward_iterator_tag&) -- STLport 4.6 insert of the range [first, last) before position (in place when capacity allows, else reallocate)
// Leaf: ??$_M_range_insert@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@?$vector@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$allocator@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@2@@std@@QAEXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@1@00ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FC950, 476 bytes, thiscall `ret 10h`.
// Identity (proven): STLport 4.6 _vector.h `_M_range_insert(iterator, _ForwardIterator, _ForwardIterator, const forward_iterator_tag&)`
//   line for line (distance, capacity test, elems_after split with __uninitialized_copy / __copy_backward / copy, else advance /
//   two __uninitialized_copy / copy, else the reallocation: (max) length, allocate, three __uninitialized_copy, _M_clear, _M_set)
//   over the keyed animation-event element of the neighbouring _M_fill_insert 0x006FC7A0 and _M_insert_overflow 0x006FC6A0; every
//   __uninitialized_copy call (0x006FBAE0) takes the shifted _M_finish too, so _ForwardIterator is the non-const pointer. Callers:
//   the member-template insert(pos, first, last) thunk 0x006FD000 and two tail sites. The catalog label
//   "AnimEventVector_ReallocateInsert" is descriptive.
// Callees: __uninitialized_copy @ 0x006FBAE0, __copy_backward @ 0x006FB830, __copy @ 0x006FBC50 (copy's pointer path),
//   __destroy_aux @ 0x006FB8A0, malloc @ 0x00BFEA0E, free @ 0x00BFEA14.
// Shape: the tag-taking helpers are same-TU noinline __fastcall instantiations with their STLport bodies (as in 0x006FC7A0);
//   at landing the retail COMDATs win.
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
typedef std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > Pair;
template void std::vector<Pair>::_M_range_insert<Pair*>(Pair*, Pair*, Pair*, const std::forward_iterator_tag&);
