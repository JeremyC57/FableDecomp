// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x007E8FE0 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAVCThing@@MU?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E9D00, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<CThing*, float, std::less<CThing*>, std::allocator<std::pair<CThing* const, float> > >, the type of the landed callee 0x007E8FE0
//   (_M_erase).
// Name: FableWin.pdb, tc_avoid_region_exit.obj. Order: this body directly follows the container's constructor 0x007E9CC0 (its row still has a
//   stand-in name); VC7.1 emits a container's constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase007e8fe0@@QAE@XZ, shared with 0x007E99A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThing;

template std::map<CThing*, float, std::less<CThing* >, std::allocator<std::pair<CThing* const, float > > >::~map();
