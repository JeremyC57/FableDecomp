// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00696970 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@W4EActionRegisteredType@@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@U?$less@W4EActionRegisteredType@@@3@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00696D60, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<EActionRegisteredType, std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >,
//   std::_Select1st<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > >, std::less<EActionRegisteredType>,
//   std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >, the type of the landed callee 0x00696970
//   (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00696EB0, directly follows the container's constructor 0x00696E70 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00696970@@QAE@XZ, shared with 0x00696EB0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EActionRegisteredType.h"
#include "engine/CCountedPointer.h"
class CCreatureActionBase;

template std::_Rb_tree<EActionRegisteredType, std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > >, std::_Select1st<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > > >, std::less<EActionRegisteredType >, std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > > > >::~_Rb_tree();
