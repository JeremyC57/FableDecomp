// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00782FE0 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00783E60, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing> >, std::_Select1st<std::pair<unsigned __int64
//   const, CIntelligentPointer<CThing> > >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing>
//   > > >, the type of the callee 0x00782FE0 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00783FF0, directly follows the container's constructor 0x00783FB0 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00782fe0@@QAE@XZ, shared with 0x00783FF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
class CThing;

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing > >, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > > >::~_Rb_tree();
