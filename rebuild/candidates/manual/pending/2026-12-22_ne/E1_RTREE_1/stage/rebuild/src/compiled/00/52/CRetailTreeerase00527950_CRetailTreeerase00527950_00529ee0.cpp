// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00527950 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@_K_KU?$less@_K@std@@V?$allocator@U?$pair@$$CB_K_K@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529EE0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<unsigned __int64, unsigned __int64, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, unsigned __int64>
//   > >, the type of the landed callee 0x00527950 (_M_erase).
// Name: FableWin.pdb, thing_manager.obj. Order: this body directly follows the container's constructor 0x00529EA0 (its row still has a stand-in
//   name); VC7.1 emits a container's constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00527950@@QAE@XZ, shared with 0x00528E90.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<unsigned __int64, unsigned __int64, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, unsigned __int64 > > >::~map();
