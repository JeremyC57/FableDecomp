// std::__unguarded_linear_insert(SSwitchableLineList* last, SSwitchableLineList val, CSwitchableLineListLess comp) -- insertion-sort step over the 16-byte (unsigned __int64 ID, list of lines) switchable line-list entries: shift every larger entry up one slot, assign the value into the hole, destroy the by-value copy
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A81E20, 88 bytes (+ int3 padding to 96), `ret 14h` (/Gr: last in ecx; the 16-byte
//   value and the empty comparator's slot on the stack).
// Callees: list<C2DLineF>::operator= 0x00517720, the list destructor 0x005127A0 (the by-value value's list).
// Identity: element = pair<unsigned __int64, list<C2DLineF> > -- CNavigationLayer::SwitchableLineLists (Ego_r.pdb
//   CVectorMap<unsigned __int64, list<C2DLineF> >); the 0x18-byte list node is both links + one 16-byte C2DLineF. Caller:
//   __unguarded_insertion_sort_aux 0x00A82960 (this chunk). Catalog "Std_Insert_Into_Sorted_List" is descriptive.
// Shape: STLport verbatim -- `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; } *last
//   = val;` with the 64-bit key compare inline (both key words loaded before the branches, reused by the copy) and the
//   pair's implicit assignment (two key words, then the list's out-of-line operator=); the callee destroys `val`.
//   The retail key stays in ebx:edi across the in-loop operator= calls (loaded once, loop top padded to 16): VC7.1 only
//   does that when the list's operator=, destructor and range insert have same-TU noinline bodies (they never capture
//   val's address); declaration-only they are opaque and the key is re-read every iteration (86 v 88; also with the
//   pair's implicit copy ctor and with /Oa).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x005152C0 (landed): the real range insert as a same-TU noinline body.
//   0x005127A0: the list destructor (clear, then free the sentinel) as a same-TU noinline body.
//   0x00517720: list::operator= (STLport: assign the common prefix element-wise, then erase the surplus or insert the
//   rest) as a same-TU noinline body; the surplus erase 0x00512120 stays external.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a81e20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@U12@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIXPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@U10@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"

typedef std::pair<unsigned __int64,std::list<C2DLineF> > LineEntry;
typedef CKeyPairCompareLess<unsigned __int64,std::list<C2DLineF> > LineLess;
namespace std {
template void FABLE_FASTCALL __unguarded_linear_insert(LineEntry*, LineEntry, LineLess);
}
