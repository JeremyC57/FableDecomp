// std::_Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> >::erase(const long& key) -- STLport 4.6 _tree.c erase by key of a set<long>: equal_range, distance, erase(first, last); returns the number removed
// Leaf: ?erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEIABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00639590, 83 bytes, `ret 4`.
// Callees: equal_range 0x00639250 (hidden pair result), std::__distance<_Rb_tree_iterator<long,_Nonconst_traits<long> > > 0x00638C30 (cdecl, the
//   input-iterator loop), erase(first, last) 0x00638EE0 (both iterators by value).
// nfb21 (DEF69, D-DEF64-4): ported from a row-local namespace std onto stlport/fable_map.h (the 0x00638EE0 / 0x00638D70 pattern): the header's own
//   erase(const K&) text with equal_range / erase(first, last) kept out of line (FABLE_RETAIL_STLP_POST_DEED_RANGE_OUTLINE) and STLport's
//   distance() / out-of-line input __distance (FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE, FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE).
//   Explicit instantiation of the one member. Self and bytes unchanged.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // pick-any: _Rb_global<bool>::_M_increment 0x004292C0 (retail keeps a size-optimised copy)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_POST_DEED_RANGE_OUTLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template size_t std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::erase(const long&);
