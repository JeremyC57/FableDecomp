// std::vector::_M_insert_overflow(SKeyedList* position, const SKeyedList& x, const __false_type&, unsigned int fill_len, bool atend) -- grow the (unsigned __int64 key, list<C2DLineF>) pair vector: allocate old size + max(old size, fill_len), copy the head, construct fill_len copies of x, copy the tail unless inserting at the end, destroy and free the old elements
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A84C20, 208 bytes, thiscall `ret 14h`.
// Identity: callers 0x00A84FE2 (the landed push_back 0x00A84FB0) and 0x00A85325 (CVectorMap<unsigned __int64,
//   list<C2DLineF> >::Insert 0x00A852B0) in the navigation quad-tree TU. The catalog label "Vector_InsertN_MusicSetEntry"
//   is descriptive (no music type is touched).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x00A83030 (x2), pair copy constructor 0x00A825D0,
//   __uninitialized_fill_n 0x00A830A0, __destroy_aux 0x00A83420 (landed).
// Shape: STLport 4.x `_M_insert_overflow` for a non-POD element (`__false_type`), as the landed 0x00A96B30: the
//   reference-returning `(max)` over the old size in the `push ecx` frame word, `allocate(len)` = `len ? malloc(len * 16)
//   : 0`, every empty tag temporary homed in the `atend` slot (same-TU noinline stand-ins for the tag-taking callees), the
//   one-element `_Construct` calling the out-of-line pair copy constructor behind the placement null test, then `_M_clear`
//   (`_Destroy` -> `__destroy_aux(start, finish, __false_type())`, deallocate) and `_M_set`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-ins (retail compiled these templates in this TU; VC7.1 homes the empty tag temporaries over the LIVE
//   `atend` slot only when it can see that the callee never reads the tag).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a84c20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@V?$allocator@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@@2@@std@@IAEXPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;
template void std::vector<Entry>::_M_insert_overflow(Entry*, const Entry&, const std::__false_type&, unsigned int, bool);
