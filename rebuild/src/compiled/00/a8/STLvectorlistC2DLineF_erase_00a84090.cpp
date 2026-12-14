// std::vector<list<C2DLineF> >::erase(list<C2DLineF>* first, list<C2DLineF>* last) -- remove a range of per-cell line lists: assign the tail down over the range list by list, destroy the left-over lists at the end, pull the finish pointer back
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A84090, 78 bytes, thiscall `ret 8`, returns `first`.
// Identity: callers 0x00A84F7B and 0x00A85273 -- the latter is vector<list<C2DLineF> >::resize 0x00A85240 (the shrink arm,
//   from CNavQuadTree::InitialiseLines 0x00A7A5E0 on a layer's line lists). The 4-byte element is the STLport list
//   (sentinel pointer) whose operator= is 0x00517720. The catalog's "Vector_DestroyBackwardIterate" is descriptive.
// Callees: list::operator= 0x00517720, __destroy_aux(first, last, __false_type) 0x00A827D0 (/Gr `__fastcall`, `ret 4`).
// Shape: STLport `pointer i = copy(last, _M_finish, first); _Destroy(i, _M_finish); _M_finish = i; return first;` --
//   copy() takes the __false_type arm into the inline random-access `__copy` loop (`for (n = last - first; n > 0; --n)
//   *result++ = *first++;`, the source addressed as result + (last - first)), then _Destroy's empty tag is homed in the
//   LIVE `first` argument slot (`first` is re-read from it for the return), which VC7.1 only does when the
//   tag-taking __destroy_aux has a visible body that never touches the tag: hence the same-TU noinline stand-in. With a
//   plain `inline` the operator=-calling __copy loop stays out of line (a `__cdecl` call), so it is `__forceinline`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-in for __destroy_aux 0x00A827D0 (retail compiled it in this TU with the list destructor inline); it never
//   touches the tag, which lets VC7.1 home the tag in the live `first` slot as retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a84090 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?erase@?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@QAEPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@2@PAV32@0@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
template Lines* std::vector<Lines>::erase(Lines*, Lines*);
