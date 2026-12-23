// std::map<CThingBuilding*, list<CThingAICreature*> >::operator[](CThingBuilding* const& k) -- STLport subscript: lower_bound, insert (k, empty list) when absent, return the building's creature list
// Leaf: ??A?$map@PAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@QAEAAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@1@ABQAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051BF90, 200 bytes, thiscall, `ret 4`, returns &(*it).second.
// Identity: the manifest's "std::map::insert" is propagated. Ego_r.pdb names ??A?$map@PAVCThingBuilding@@V?$list@PAVCThingAICrea...
//   (the only map-of-list subscript in the PDB name set); the 20 callers are CWorldMap::PopulateRegionWithVillagers
//   0x00502E90 and its helper 0x005029A0, which also use the landed AddToWorkBuildingList 0x005003E0 on the same
//   map<CThingBuilding*, list<CThingAICreature*> >; the landed pair copy constructor 0x00517590 is this value_type's.
// Callees: malloc 0x00BFEA0E (two list sentinels), list::_M_insert_dispatch(iterator, const_iterator, const_iterator,
//   const __false_type&) 0x00513B60 (the list copy constructor's insert(begin(), x.begin(), x.end())),
//   _Rb_tree::insert_unique(iterator, const value_type&) 0x0051B1E0, ~list 0x004AB4F0 (twice: the pair, then `_Tp()`).
// Shape: STLport 4.6 map::operator[] verbatim with `_M_lower_bound` inline (`jb` pointer compare).
//   `__default_constructed((list*)0)` builds the empty list temporary (allocate(1) = malloc(0xC), self-linked through
//   a local, published late), `value_type(k, _Tp())` copy-constructs it inline into the pair (second sentinel, then the
//   out-of-line _M_insert_dispatch with the empty `__false_type` tag homed in the dead `k` argument slot), and the
//   insert_unique result is returned through that same slot. The iterator has a user copy constructor (built in its
//   argument slot), the const_iterator only a converting one (plain pushes). Both temporaries die through the
//   out-of-line ~list, the pair first. ~list, _M_insert_dispatch and insert_unique need their bodies in view and out of line (the
//   opt-ins below): VC7.1 then sees that the temporaries' addresses are not captured, drops the proxies' `(_Node*)0` stores,
//   keeps the temporary's sentinel in esi (begin/end read from the register) and `this`/&k in ebx/ebp; with
//   declaration-only callees it re-reads the sentinel from memory and homes the temporary in the dead `k` slot.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE   // ~_List_base 0x004AB4F0 stays a call, body visible
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
template std::list<CThingAICreature*>& std::map<CThingBuilding*, std::list<CThingAICreature*> >::operator[](CThingBuilding* const&);
