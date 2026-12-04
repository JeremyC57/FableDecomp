// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z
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
template std::pair<NameTree::iterator,bool> NameTree::insert_unique(const CCharString&);
