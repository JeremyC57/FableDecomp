// std::vector::_M_fill_insert(CIDrawEnvironmentParams::CThemeChannel* position, unsigned int n, const CThemeChannel& x) -- STLport insert of n copies of an environment theme channel: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6B30, 325 bytes, thiscall, `ret 0Ch`, 0x1F8-byte frame (x_copy).
// Identity: the catalog's "CFeatDefVector_Resize" is a descriptive auto label (CFeatDef is 100 bytes). The element is
//   CIDrawEnvironmentParams::CThemeChannel (0x1F0 bytes in retail, see 0x006B6010); every callee is a landed row of the
//   same vector: copy ctor 0x006B6010, __uninitialized_copy 0x006B6500, __copy_backward 0x006B6250, fill 0x006B6560,
//   uninitialized_fill_n 0x006B6590, ~CThemeChannel 0x006B5B80 and _M_insert_overflow 0x006B6990.
// Callees: as above (all helpers `__fastcall` from the /Gr TU, the tags by reference; _M_insert_overflow thiscall with
//   atend defaulted to false: `push 0`).
// Shape: STLport 4.6 `_M_fill_insert` verbatim: `_Tp __x_copy = __x;` (the out-of-line implicit copy constructor into the
//   frame), `elems_after = finish - position`, the `elems_after > n` slide (copy the last n into the spare room, move the
//   rest back with __copy_backward_ptrs -> __copy_backward(.., random_access_iterator_tag(), (int*)0), fill the gap) or
//   the short-tail path (uninitialized_fill_n of the overhang, copy the tail after it, fill the old tail); both fill calls
//   tail-merge before x_copy's out-of-line destructor. The helpers are visible bodies of the shared headers, kept out of line, so VC7.1
//   keeps the empty tags and the spilled `old_finish - n` / `n - elems_after` words in the frame as retail does.
// Inline-budget: the *_NOINLINE switches and FABLE_STLP_OUTOFLINE_UNINIT_COPY (stlport/fable_containers.h) -- Fable.exe calls 0x006B6500, 0x006B6250,
//   0x006B6560 and 0x006B6590 from here; without any one of them these bytes differ at 0x15.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "stlport/fable_vector_float_copy_size.h"
#include "engine/CIDrawEnvironment.h"

typedef CIDrawEnvironmentParams::CThemeChannel CThemeChannel;
template void std::vector<CThemeChannel>::_M_fill_insert(CThemeChannel*, unsigned int, const CThemeChannel&);
