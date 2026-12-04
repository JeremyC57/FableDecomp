// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCCharString@@@2@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::_Rb_tree<CCharString,CCharString,std::_Identity<CCharString>,
    std::less<CCharString>,std::allocator<CCharString> > NameTree;
template void NameTree::_M_erase(std::_Rb_tree_node<CCharString>*);
