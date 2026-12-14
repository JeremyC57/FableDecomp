// std::vector<unsigned char>::_M_fill_insert(unsigned char* position, size_t n, const unsigned char& x) -- STLport fill-insert of n copies of x
// Retail 0x00485F3A, 174 bytes, `ret 0Ch` (catalog label "std::deque::insert" / "ByteVector_InsertFill" is a
// propagated placeholder; the body is STLport 4.x vector::_M_fill_insert for a POD element). Used by
// LoadGameStateInternal to grow its byte buffer.
// Body (STLport verbatim, POD flavour): with room for n more bytes, copy x, then either slide the tail up
// (uninitialized copy of the last n bytes, _M_finish += n, backward copy, fill the hole) or fill past the end
// first (uninitialized_fill_n, then copy the old tail after it, fill the old range); without room hand over to
// _M_insert_overflow(position, x, __true_type(), n) (0x00485B6C).
// Callees (all `__fastcall` STLport helpers: first in ecx, second in edx): __copy_trivial @ 0x00405BA0 (the POD
// __uninitialized_copy), __copy_trivial_backward @ 0x00405BC0 (the POD __copy_backward_ptrs), fill(unsigned
// char*, unsigned char*, const unsigned char&) @ 0x0047CE40 (memset; also the POD uninitialized_fill_n).
// Shape: frame-pointer size TU; x_copy lives in the high byte of the `x` slot, elems_after / old_finish - n in
// the dead `n` slot, and the __true_type temporary for _M_insert_overflow overlays the high byte of the still-live
// `position` slot (`lea eax,[ebp+0Bh]`). That last homing needs _M_insert_overflow as a same-TU noinline
// template body with the tag parameter unnamed (GOTCHAS empty-tag rule; the stand-in reads x through its
// reference and never touches the tag).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-in for 0x00485B6C: grow, copy the head, fill, copy the tail (reads x, never the tag).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00485f3a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_BYTE_GROWTH_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {template void vector<unsigned char>::_M_fill_insert(iterator,unsigned int,const unsigned char&);}
