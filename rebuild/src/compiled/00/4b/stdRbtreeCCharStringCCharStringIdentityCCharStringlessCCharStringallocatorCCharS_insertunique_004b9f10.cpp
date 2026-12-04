// Leaf: ??$insert_unique@PBVCCharString@@@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAEXPBVCCharString@@0@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_SET_RANGE
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>,
                      std::less<CCharString>, std::allocator<CCharString> > NameTree;

template void NameTree::insert_unique<const CCharString*>(const CCharString*, const CCharString*);
