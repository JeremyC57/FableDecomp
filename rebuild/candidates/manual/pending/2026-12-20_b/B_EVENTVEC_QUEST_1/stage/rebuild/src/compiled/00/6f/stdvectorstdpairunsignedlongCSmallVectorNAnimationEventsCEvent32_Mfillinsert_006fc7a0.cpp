// std::vector<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent,32> > >::_M_fill_insert(iterator position, size_type n, const value_type& x) -- STLport 4.6 insert of n copies of x before position (in place when capacity allows, else through _M_insert_overflow)
// Leaf: ?_M_fill_insert@?$vector@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$allocator@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@2@@std@@QAEXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@2@IABU32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FC7A0, 319 bytes, thiscall `ret 0Ch`.
// Identity (proven): the body is STLport 4.6 _vector.c `_M_fill_insert` line for line (n == 0 test, capacity test, x_copy, the
//   elems_after > n split with __uninitialized_copy / __copy_backward / fill, else uninitialized_fill_n / __uninitialized_copy /
//   fill, else _M_insert_overflow(position, x, _IsPODType(), n) with atend = false) over the 12-byte element whose callees are
//   already landed for pair<unsigned long, CSmallVector<NAnimationEvents::CEvent,32> > (the keyed animation-event vector):
//   _M_insert_overflow 0x006FC6A0, CSmallVector::Copy 0x006FB5C0 (FableWin.pdb, protected), __uninitialized_copy 0x006FBAE0,
//   __uninitialized_fill_n 0x006FBB30, __copy_backward 0x006FB830, fill 0x006FBBD0. The catalog label "AnimEventVector_Insert"
//   is descriptive.
// Callees: as above, plus operator delete[] @ 0x00BFEB1C (x_copy's CSmallVector destructor).
// Shape: the tag-taking helpers are same-TU noinline __fastcall instantiations with their STLport bodies (declared-only
//   they spill `finish - n` into the x argument slot instead of retail's n slot); at landing the retail COMDATs win.
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
typedef std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > Pair;
template void std::vector<Pair>::_M_fill_insert(Pair*, unsigned int, const Pair&);
