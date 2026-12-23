// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x007E8FE0 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@M@std@@U?$_Select1st@U?$pair@QAVCThing@@M@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E99A0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<CThing*, std::pair<CThing* const, float>, std::_Select1st<std::pair<CThing* const, float> >, std::less<CThing*>,
//   std::allocator<std::pair<CThing* const, float> > >, the type of the landed callee 0x007E8FE0 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x007E9D00, directly follows the container's constructor 0x007E9CC0 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase007e8fe0@@QAE@XZ, shared with 0x007E9D00.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThing;

template std::_Rb_tree<CThing*, std::pair<CThing* const, float >, std::_Select1st<std::pair<CThing* const, float > >, std::less<CThing* >, std::allocator<std::pair<CThing* const, float > > >::~_Rb_tree();
