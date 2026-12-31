// std::list<CNavQuadTreeMap>::~list() -- STLport list destructor: clear the nodes (_List_base::clear 0x00A17390), then free the sentinel node
// Leaf: ??1?$list@VCNavQuadTreeMap@@V?$allocator@VCNavQuadTreeMap@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A17570, 25 bytes, thiscall. The same code stands at 0x00A17510 (~_List_base); in every landed pair of the two destructors ~list has the higher address.
// Element type: CNavigatorManager::QuadTrees +0x24 (Ego_r.pdb), destroyed by the deleting destructor 0x00A175A0.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#include "engine/CNavQuadTreeMap.h"
#include "stlport/fable_containers.h"

template std::list<CNavQuadTreeMap, std::allocator<CNavQuadTreeMap> >::~list();
