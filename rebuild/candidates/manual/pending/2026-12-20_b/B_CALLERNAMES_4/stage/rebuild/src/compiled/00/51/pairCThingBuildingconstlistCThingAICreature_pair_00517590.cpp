// pair<CThingBuilding* const, list<CThingAICreature*> >::pair(const pair& o) -- STLport pair copy constructor (out of line): copy the building key, then copy-construct the creature list (fresh sentinel + insert(begin(), o.begin(), o.end()))
// Leaf: ??0?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@QAE@ABU01@@Z
//
// Retail 0x00517590, 73 bytes (+ int3 padding to 80), thiscall `ret 4`.  Callees: 0x00BFEA0E malloc (the list's 0xC-byte sentinel node),
//   0x00513B60 list<CThingAICreature*>::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last,
//   const __false_type&) (`ret 10h`).
// Callers: the map's _M_insert 0x0051AA00 (twice, building the 0x18-byte node's value) and 0x005190A5 / 0x00519C69.
// Identity: the map is keyed by a pointer (unsigned `jb` compare in 0x0051AA00) and maps to a list of 4-byte values;
//   Ego_r.pdb's one type of that shape is map<CThingBuilding*, list<CThingAICreature*> >, next to the landed
//   CIsHouseLargerThan (0x00512410) building code.
// Shape: STLport `pair(const pair& o) : first(o.first), second(o.second) {}` with list's copy constructor inline:
//   `_List_base(a)` (proxy zeroed, allocate(1) = malloc(0xC), sentinel self-linked) then `insert(begin(), x.begin(),
//   x.end())` forwarding to the out-of-line _M_insert_dispatch.  As in the landed 0x00A84470 recipe, _M_insert_dispatch
//   gets a same-TU __declspec(noinline) body so the empty `__false_type()` temporary overlays the dead argument slot
//   (`lea ebx,[esp+10h]`); iterator has a user copy ctor (pos is built in its slot through `mov ecx,esp`), and
//   const_iterator only a converting one (first/last are plain pushes).
// Label: catalog "DoublyLinkedListNode_CreateAndCopy" (propagated).
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#include "stlport/fable_containers.h"
class CThingBuilding;
class CThingAICreature;
template std::pair<CThingBuilding* const, std::list<CThingAICreature*> >::pair(const std::pair<CThingBuilding* const, std::list<CThingAICreature*> >&);
