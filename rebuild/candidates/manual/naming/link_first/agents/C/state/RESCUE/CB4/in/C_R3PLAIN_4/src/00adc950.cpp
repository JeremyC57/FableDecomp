// std::list<CVertexGroupBlock>::~list() -- STLport 4.6 _list.h: the implicit destructor, ~_List_base expanded
// Leaf: ??1?$list@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC950, 25 bytes; unreferenced in retail (no call, no data).
// Identity: it calls 0x00ADC250, _List_base<CVertexGroupBlock>::clear (CVertexGroupBlockOptimiser::Blocks). The twin 0x00ADC830 has the same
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

template std::list<CVertexGroupBlock, std::allocator<CVertexGroupBlock> >::~list();
