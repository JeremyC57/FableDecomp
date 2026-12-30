// Leaf: ??$_M_range_insert@PAVCMapInfo@@@?$vector@VCMapInfo@@V?$allocator@VCMapInfo@@@std@@@std@@QAEXPAVCMapInfo@@00ABUforward_iterator_tag@1@@Z
// std::vector<CMapInfo>::_M_range_insert<CMapInfo*>(CMapInfo* pos, CMapInfo* first, CMapInfo* last, const forward_iterator_tag&) -- STLport vector insert(pos, first, last): shift the tail in place when capacity allows, else reallocate to size + max(size, n) and copy prefix, range and suffix
// Retail: Fable.exe (TLC, VC7.1) @ 0x00519CD0, 480 bytes, thiscall `ret 10h` (pos, first, last, the tag reference).
//   Callers: the inline insert(pos, first, last) wrapper 0x0051AB88 (jmp) and 0x0051B404 / 0x0051B5D0 (the CWorldMap
//   Maps array). The catalog label "Vector_InsertRange_Optimized" is descriptive.
// Callees: __uninitialized_copy @ 0x00513830 (CMapInfo copy constructor 0x005110B0 inside), __copy_backward @ 0x00513D40,
//   __copy @ 0x005150E0 (copy() reduced through __copy_aux / __copy_ptrs), malloc @ 0x00BFEA0E, __destroy_aux
//   @ 0x00515250, free @ 0x00BFEA14.
// Name: the iterators are CMapInfo*: the copies of [first, last) and those of the vector's own elements all call the one __uninitialized_copy 0x00513830.
// Shape: STLport 4.6 member-template `_M_range_insert(pos, first, last, const forward_iterator_tag&)`, the shared header's body, explicitly instantiated. The
//   copy helpers are out of line and never touch their tag, so all tag temporaries stand on the (still live) `first` argument slot, as in retail.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CMAPINFO_ASSIGN_BODY      // operator= is the pick-any function 0x00513BF0
#define FABLE_RETAIL_CMAPINFO_LOADBINARY
#include "engine/CMapInfo.h"


template void std::vector<CMapInfo>::_M_range_insert<CMapInfo*>(CMapInfo*, CMapInfo*, CMapInfo*, const std::forward_iterator_tag&);
