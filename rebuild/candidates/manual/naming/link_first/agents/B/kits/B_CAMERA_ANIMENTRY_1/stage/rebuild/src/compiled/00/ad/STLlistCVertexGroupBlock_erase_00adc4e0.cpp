// std::list<CVertexGroupBlock>::erase(iterator first, iterator last) -- unlink and destroy a run of blocks from the optimiser's block list (each block's group map and group vector), return last
// Leaf: ?erase@?$list@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAE?AU?$_List_iterator@VCVertexGroupBlock@@U?$_Nonconst_traits@VCVertexGroupBlock@@@std@@@2@U32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC4E0, 0xC1 bytes, thiscall (`this` unused), `ret 0Ch` (hidden iterator
// result, first, last), returns the result pointer.
// Identity: the list node is {next +0, prev +4, CVertexGroupBlock +8} (map header +0x14, map count +0x18, vector start
// +8): Ego_r.pdb CVertexGroupBlockOptimiser::Blocks, list<CVertexGroupBlock>; same node destruction as the sibling
// _List_base::clear 0x00ADC250. Catalog "LTextTreeWalkThrough_DestroyRange" is propagated.
// Callees: _Rb_tree<unsigned long, pair<const unsigned long, long>, ...>::_M_erase(node) @ 0x004507A1, free @
// 0x00BFEA14 (tree nodes, tree header, vector storage, the list node).
// Shape: STLport 4.x `while (first != last) erase(first++); return last;` with erase(iterator) inline (`prev->next =
// next; next->prev = prev; _Destroy(&n->_M_data); deallocate(n)`); the post-increment writes the advanced node back
// into the `first` argument slot; ~CVertexGroupBlock inline (top level of _M_erase inlined).
// Port: shared stlport/fable_map.h, stlport/fable_containers.h and engine/CVertexGroupBlock.h in the form of landed 0x00ADD020 and 0x00A96DA0.
//   FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER gives the copies of the map<unsigned long, long> tree members the size bodies of their homes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_RANGE
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template std::list<CVertexGroupBlock>::iterator std::list<CVertexGroupBlock>::erase(std::list<CVertexGroupBlock>::iterator, std::list<CVertexGroupBlock>::iterator);
