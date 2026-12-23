// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x005E1F30 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E2980, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<CCharString, std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase> >, std::_Select1st<std::pair<CCharString const,
//   CIVCountedPointer<CAnimComponentBase> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const,
//   CIVCountedPointer<CAnimComponentBase> > > >, the type of the landed callee 0x005E1F30 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x005E30C0, directly follows the container's constructor 0x005E3080 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase005e1f30@@QAE@XZ, shared with 0x005E30C0.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CIVCountedPointer.h"
class CAnimComponentBase;

template std::_Rb_tree<CCharString, std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase > >, std::_Select1st<std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase > > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase > > > >::~_Rb_tree();
