// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00869BB0 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@V?$CDefPointer@$$CBVCArmourDef@@@@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@U?$_Select1st@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@3@V?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00869E70, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<CDefPointer<CArmourDef const>, std::pair<CDefPointer<CArmourDef const> const, float>,
//   std::_Select1st<std::pair<CDefPointer<CArmourDef const> const, float> >, CCompareDefPointer<CArmourDef const, float>,
//   std::allocator<std::pair<CDefPointer<CArmourDef const> const, float> > >, the type of the landed callee 0x00869BB0 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00869F00, directly follows the container's constructor 0x00869EC0 and is ~multimap;
//   this one is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// A multimap, not a map: the constructor 0x00869EC0 is multimap's.
// Was the stand-in ??1CRetailTree_erase00869bb0@@QAE@XZ, shared with 0x00869F00.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/CCompareDefPointer.h"
#include "engine/CArmourDef.h"

template std::_Rb_tree<CDefPointer<CArmourDef const >, std::pair<CDefPointer<CArmourDef const > const, float >, std::_Select1st<std::pair<CDefPointer<CArmourDef const > const, float > >, CCompareDefPointer<CArmourDef const, float >, std::allocator<std::pair<CDefPointer<CArmourDef const > const, float > > >::~_Rb_tree();
