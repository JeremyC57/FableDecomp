// std::vector::_M_fill_insert(CIDrawEnvironmentParams::CThemeChannel* position, unsigned int n, const CThemeChannel& x) -- STLport insert of n copies of an environment theme channel: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@UCThemeChannel@CIDrawEnvironmentParams@@V?$allocator@UCThemeChannel@CIDrawEnvironmentParams@@@std@@@std@@QAEXPAUCThemeChannel@CIDrawEnvironmentParams@@IABU34@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6B30, 325 bytes, thiscall, `ret 0Ch`, 0x1F8-byte frame (x_copy).
// Identity: the catalog's "CFeatDefVector_Resize" is a descriptive auto label (CFeatDef is 100 bytes). The element is
//   CIDrawEnvironmentParams::CThemeChannel (0x1F0 bytes in retail, see 0x006B6010); every callee is a landed row of the
//   same vector: copy ctor 0x006B6010, __uninitialized_copy 0x006B6500, __copy_backward 0x006B6250, fill 0x006B6560,
//   uninitialized_fill_n 0x006B6590 (both assigning helpers call operator= 0x006B6180), ~CThemeChannel 0x006B5B80 and _M_insert_overflow 0x006B6990.
// Callees: as above (all helpers `__fastcall` from the /Gr TU, the tags by reference; _M_insert_overflow thiscall with
//   atend defaulted to false: `push 0`).
// Shape: STLport 4.6 `_M_fill_insert` verbatim: `_Tp __x_copy = __x;` (the out-of-line implicit copy constructor into the
//   frame), `elems_after = finish - position`, the `elems_after > n` slide (copy the last n into the spare room, move the
//   rest back with __copy_backward_ptrs -> __copy_backward(.., random_access_iterator_tag(), (int*)0), fill the gap) or
//   the short-tail path (uninitialized_fill_n of the overhang, copy the tail after it, fill the old tail); both fill calls
//   tail-merge before x_copy's out-of-line destructor. The helpers are those of stlport/fable_containers.h, kept out of line, so VC7.1
//   keeps the empty tags and the spilled `old_finish - n` / `n - elems_after` words in the frame as retail does.
// Classes: std::vector from stlport/fable_containers.h, CThemeChannel with its real members (CArray texture sets) from engine/CIDrawEnvironment.h.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_COPY_DECL_ONLY
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN_DECL_ONLY
#include "engine/CIDrawEnvironment.h"

template void std::vector<CIDrawEnvironmentParams::CThemeChannel>::_M_fill_insert(CIDrawEnvironmentParams::CThemeChannel*, unsigned int, const CIDrawEnvironmentParams::CThemeChannel&);
