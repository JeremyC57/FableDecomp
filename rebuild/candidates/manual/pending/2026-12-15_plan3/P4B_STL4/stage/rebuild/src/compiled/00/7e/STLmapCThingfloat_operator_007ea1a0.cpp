// std::map<CThing*, float>::operator[](CThing* const& key) -- the distance slot of a thing in CTCAvoidRegionExit::DistMap: lower_bound walk, and a (key, 0.0f) pair inserted at that hint when the key is absent
// Grade: RELOCATION_MATCH -- chunk-422 recipe: insert_unique(hint, v) 0x007E9DE0 receives the pair temporary's address; a same-TU
//   noinline stand-in that READS v but never keeps its address lets VC7.1 store the pair's 0.0f after the hidden-result push, as
//   retail (a stand-in that ignores v lets VC drop the pair stores altogether: 101 bytes).
// Leaf: ??A?$map@PAVCThing@@MU?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@QAEAAMABQAVCThing@@@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EA1A0, 115 bytes (`ret 4`). STLport map<CThing*, float>::operator[] instantiated
//   for CTCAvoidRegionExit::DistMap (0x013BAF00); its one caller is CTCAvoidRegionExit::UpdateMarkers (`DistMap[parent] =
//   dist` @ 0x007E994A). Catalog label `RBTree_LowerBound` names only the first half.
// Callees: _Rb_tree::insert_unique(iterator hint, const value_type&) @ 0x007E9DE0 (manifest "RBTree_InsertOrFind": hidden
//   iterator result, the hint by value built in its argument slot).
// Layout: STLport _Rb_tree header-node pointer at +0, node parent +4, left +8, right +0xc, key +0x10, value +0x14.
// Shape: STLport 4.6 operator[] verbatim -- `iterator i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first))
//   i = insert(i, value_type(k, T())); return (*i).second;` with the STLport iterator (body-assignment constructors over
//   _Rb_tree_base_iterator); retail homes the returned iterator in the dead key-argument slot.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CThing;


template class std::map<CThing*, float>;