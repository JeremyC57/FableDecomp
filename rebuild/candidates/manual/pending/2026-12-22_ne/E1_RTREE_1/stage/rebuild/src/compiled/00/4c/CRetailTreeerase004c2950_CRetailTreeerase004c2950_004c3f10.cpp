// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x004C2950 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@PAXU?$pair@QAXVCRGBColour@@@std@@U?$_Select1st@U?$pair@QAXVCRGBColour@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3F10, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<void*, std::pair<void* const, CRGBColour>, std::_Select1st<std::pair<void* const, CRGBColour> >, std::less<void*>,
//   std::allocator<std::pair<void* const, CRGBColour> > >, the type of the landed callee 0x004C2950 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x004C4310, directly follows the container's constructor 0x004C42D0 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase004c2950@@QAE@XZ, shared with 0x004C4310.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CRGBColour.h"

template std::_Rb_tree<void*, std::pair<void* const, CRGBColour >, std::_Select1st<std::pair<void* const, CRGBColour > >, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour > > >::~_Rb_tree();
