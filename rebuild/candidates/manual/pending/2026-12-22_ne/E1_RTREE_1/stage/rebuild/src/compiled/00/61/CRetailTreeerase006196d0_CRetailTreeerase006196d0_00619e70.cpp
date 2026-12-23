// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x006196D0 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@JVCRegion@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619E70, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<long, CRegion, std::less<long>, std::allocator<std::pair<long const, CRegion> > >, the type of the landed callee 0x006196D0
//   (_M_erase).
// Name: FableWin.pdb, tc_inventory_map.obj. Order: this body directly follows the container's constructor 0x00619E30; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase006196d0@@QAE@XZ, shared with 0x00619D00.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CRegion.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<long, CRegion, std::less<long >, std::allocator<std::pair<long const, CRegion > > >::~map();
