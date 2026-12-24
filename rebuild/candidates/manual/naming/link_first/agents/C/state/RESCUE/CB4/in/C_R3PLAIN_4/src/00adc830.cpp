// std::_List_base<CVertexGroupBlock>::~_List_base() -- STLport 4.6 _list.h: clear the nodes (out-of-line clear @ 0x00ADC250), then free the sentinel node
// Leaf: ??1?$_List_base@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC830, 25 bytes; unreferenced in retail (no call, no data).
// Identity: it calls 0x00ADC250, _List_base<CVertexGroupBlock>::clear (CVertexGroupBlockOptimiser::Blocks). The twin 0x00ADC950 has the same
//   body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290 (descriptive_names.tsv line).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                  // 0x00ADC250
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template std::_List_base<CVertexGroupBlock, std::allocator<CVertexGroupBlock> >::~_List_base();
