// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00755E80 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00756720, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, long> >, std::_Select1st<std::pair<CCharString const, std::pair<long,
//   long> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, long> > > >, the type of the landed callee
//   0x00755E80 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00756AB0, directly follows the container's constructor 0x00756A70 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00755e80@@QAE@XZ, shared with 0x00756AB0.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, long > >, std::_Select1st<std::pair<CCharString const, std::pair<long, long > > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, std::pair<long, long > > > >::~_Rb_tree();
