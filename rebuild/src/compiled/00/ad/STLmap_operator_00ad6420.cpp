// std::map::operator[](const unsigned long& k) -- map<unsigned long, float>::operator[]: find a group's weight by index, inserting 0.0f when absent (COptimisedVertex::Groups)
// Leaf: ??A?$map@KMU?$less@K@std@@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAEAAMABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD6420, 0x73 bytes, thiscall, `ret 4`, returns &(*i).second.
// Identity: the callee 0x00AD5030 is the landed _Rb_tree::insert_unique(iterator, const value_type&) of
//   pair<unsigned, float> (node: key +0x10, float +0x14); Ego_r.pdb QuadricOptimiserInternals::COptimisedVertex::Groups
//   is map<unsigned long, float>. Catalog "BTreeMap_FindOrInsert" is descriptive.
// Callee: _Rb_tree::insert_unique(iterator, const value_type&) @ 0x00AD5030 (iterator by value built in the argument
//   slot through its user copy constructor, result through the hidden pointer -- homed in the dead `k` slot).
// Shape: STLport `i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first)) i = insert(i, value_type(k, _Tp()));
//   return (*i).second;`. Recipe (retry pass 3): a same-TU noinline insert_unique stand-in that READS v but never keeps
//   its address schedules the late 0.0f store after the hidden-result push as retail (cf. landed 0x009B7BC0).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"

template float& std::map<unsigned long, float>::operator[](const unsigned long&);
