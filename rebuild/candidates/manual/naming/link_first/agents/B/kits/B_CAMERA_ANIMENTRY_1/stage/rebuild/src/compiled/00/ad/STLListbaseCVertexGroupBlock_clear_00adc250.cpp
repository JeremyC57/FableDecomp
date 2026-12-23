// std::_List_base<CVertexGroupBlock>::clear() -- free every node of the optimiser's block list (each block's group map and group vector destroyed in place) and relink the sentinel to itself
// Leaf: ?clear@?$_List_base@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC250, 0xB7 bytes (+ int3 padding), thiscall, plain `ret`.
// Identity: the list node is {next +0, prev +4, CVertexGroupBlock +8} (map count at node +0x18, map header +0x14,
// vector start +8): Ego_r.pdb CVertexGroupBlockOptimiser::Blocks, list<CVertexGroupBlock>. Catalog
// "LTextTreeWalkThrough_Cleanup" is propagated.
// Callees: _Rb_tree<unsigned long, pair<const unsigned long, long>, ...>::_M_erase(node) @ 0x004507A1, free @
// 0x00BFEA14 (tree nodes, tree header, vector storage, the list node).
// Shape: STLport 4.x `cur = node->next; while (cur != node) { tmp = cur; cur = cur->next; _Destroy(&tmp->_M_data);
// deallocate(tmp); } node->next = node; node->prev = node;` -- ~CVertexGroupBlock as in __destroy_aux 0x00ADC190
// (top level of _M_erase inlined); `this` and `tmp` live in the two frame words.
// Port: shared stlport/fable_map.h, stlport/fable_containers.h and engine/CVertexGroupBlock.h in the form of landed 0x00ADD020 and 0x00A96DA0.
//   FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER gives the copies of the map<unsigned long, long> tree members the size bodies of their homes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template void std::_List_base<CVertexGroupBlock, std::allocator<CVertexGroupBlock> >::clear();
