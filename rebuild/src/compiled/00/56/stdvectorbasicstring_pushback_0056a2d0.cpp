// std::vector<basic_string>::push_back(const basic_string& x) -- STLport push_back: copy-construct x at the end, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAEXABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056A2D0, 80 bytes, thiscall `ret 4`. The catalog label
//   "CTCElectrocutedEffect_PushElement" is descriptive/propagated.
// Callees: basic_string::_M_range_initialize(const char*, const char*, const forward_iterator_tag&) @ 0x00567D00
//   (landed; the in-place copy construct), vector<string>::_M_insert_overflow(pos, x, const __false_type&, 1, true)
//   @ 0x00569E30 (this chunk's row).
// Layout: STLport vector {_M_start, _M_finish, _M_end_of_storage}; basic_string<char> 12 bytes.
// Shape: STLport 4.x verbatim: `if (_M_finish != _M_end_of_storage._M_data) { _Copy_Construct(_M_finish, x);
//   ++_M_finish; } else _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` -- the copy constructor
//   inline (placement null test, zeroed _String_base, range initialise out of line); both tag temporaries take
//   the `x` argument slot.
// Source: an explicit instance of the shared stlport/fable_containers.h body over the shared std::string (link-first, C_LHNET_2); the row-local models are gone.
#include "rebuild_abi.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template void std::vector<std::string>::push_back(const std::string&);
