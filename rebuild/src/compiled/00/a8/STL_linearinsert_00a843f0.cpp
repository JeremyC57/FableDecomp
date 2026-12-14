// std::__linear_insert(SKeyedList* first, SKeyedList* last, SKeyedList value, CKeyPairCompareLess comp) -- SGI insertion-sort step over (unsigned __int64 key, list) pairs: a value below the front shifts the whole run up one slot and lands at the front, otherwise it is inserted by the unguarded backward scan
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A843F0, 128 bytes (with int3 padding), `ret 14h`: /Gr `__fastcall` (first
//   in ecx -> esi, last in edx -> edi; the 16-byte value and the empty comparator on the stack).
// Identity: the only caller 0x00A84924 is __insertion_sort 0x00A848C0 (`__linear_insert(first, i, value_type(*i), comp)`),
//   in the navigation quad-tree TU's CVectorMap<unsigned __int64, list<C2DLineF> > sort family (0x00A83570 __pop_heap,
//   0x00A84470 sort_heap). The catalog's "InsertionSort_Callback_TreeNode" is descriptive.
// Callees: __copy_backward(first, last, result, random_access_iterator_tag, int*) 0x00A821C0, list::operator= 0x00517720,
//   list::~list 0x005127A0 (the by-value `value` destroyed by the callee), the pair copy constructor 0x00A825D0 and
//   __unguarded_linear_insert(last, value, comp) 0x00A81E20 (`__fastcall`).
// Shape: SGI `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else
//   __unguarded_linear_insert(last, val, comp);` -- the inline key compare (high dword first), copy_backward's empty tag
//   homed in the dead comparator slot, the pair assignment's key dwords kept in ebx/ebp across the call, the by-value
//   copy for the unguarded scan built in its argument slot by the OUT-OF-LINE pair copy constructor, and `value`'s list
//   destroyed on both exits. The same-TU ~list stand-in keeps `value` from being address-exposed (see 0x00A83570).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-in for list::~list 0x005127A0 (the STLport clear + sentinel free): with only a declaration VC7.1 treats
//   the by-value `value` as address-exposed for the whole function and keeps its key loads behind the esp adjustments;
//   with a body it can see that `this` does not escape and schedules the loads early as retail.
//   Same-TU stand-ins for the pair copy constructor 0x00A825D0 and list::operator= 0x00517720: with declarations only,
//   VC7.1 treats `value` as address-exposed (its address goes to both) and re-reads its key after the copy_backward call;
//   with bodies that do not let the addresses escape it keeps the key in ebx/ebp as retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a843f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__linear_insert@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@U12@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIXPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@0U10@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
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
template void FABLE_FASTCALL __linear_insert(LineEntry*, LineEntry*, LineEntry, LineLess);
}
