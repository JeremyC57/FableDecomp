// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00567980 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005689C0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<long, std::pair<long const, CCountedPointer<CTexture> >, std::_Select1st<std::pair<long const, CCountedPointer<CTexture> > >,
//   std::less<long>, std::allocator<std::pair<long const, CCountedPointer<CTexture> > > >, the type of the landed callee 0x00567980 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00569260, directly follows the container's constructor 0x00569220 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00567980@@QAE@XZ, shared with 0x00569260.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CTexture;

template std::_Rb_tree<long, std::pair<long const, CCountedPointer<CTexture > >, std::_Select1st<std::pair<long const, CCountedPointer<CTexture > > >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CTexture > > > >::~_Rb_tree();
