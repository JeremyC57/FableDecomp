// Leaf: ??1?$_List_base@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAE@XZ
// std::_List_base<CVertexGroupBlock>::~_List_base() -- STLport list base destructor: clear the nodes (_List_base::clear 0x00ADC250), then free the sentinel node
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC830, 25 bytes. The same code stands at 0x00ADC950 (~list).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template std::_List_base<CVertexGroupBlock, std::allocator<CVertexGroupBlock> >::~_List_base();
