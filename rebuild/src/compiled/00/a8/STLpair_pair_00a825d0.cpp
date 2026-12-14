// std::pair::pair(const pair& o) -- copy-construct a 16-byte (unsigned __int64 ID, list of lines) switchable line-list entry: copy the key, give the list its own self-linked sentinel, then insert a copy of every line of the source list
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A825D0, 79 bytes (+ int3 padding to 80), thiscall `ret 4`, returns this.
// Callees: malloc 0x00BFEA0E (the 0x18-byte list sentinel), list<C2DLineF>::_M_insert_dispatch(iterator, const_iterator,
//   const_iterator, const __false_type&) 0x005152C0 (landed: "stdlistC2DLineF..._Minsertdispatch").
// Identity: element = pair<unsigned __int64, list<C2DLineF> > (CNavigationLayer::SwitchableLineLists, Ego_r.pdb
//   CVectorMap<unsigned __int64, list<C2DLineF> >). Callers: the vector push_back 0x00A84FB0 (landed, placement copy at
//   `last`), the uninitialized copies of this TU. Catalog "list_pair_init" is descriptive.
// Shape: STLport 4.6 pair's explicit copy ctor `first(o.first), second(o.second)` with list's copy ctor inline:
//   `_List_base(x.get_allocator())` (proxy zeroed BEFORE the malloc, sentinel linked to itself, then published), then
//   `insert(begin(), x.begin(), x.end())` -> out-of-line _M_insert_dispatch: the iterator has a user copy ctor, so `pos`
//   is built in its argument slot (`push ecx ; mov ecx,esp ; mov [ecx],eax`), the const_iterators go as plain words,
//   and the empty __false_type temporary is homed in the dead `o` argument slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a825d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@QAE@ABU01@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
namespace std {
template pair<unsigned __int64,list<C2DLineF> >::pair(const pair<unsigned __int64,list<C2DLineF> >&);
}
