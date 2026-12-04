// Leaf: ?insert@?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Const_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_SET_RANGE
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>,
                      std::less<CCharString>, std::allocator<CCharString> > NameTree;

template std::pair<std::set<CCharString>::iterator, bool> std::set<CCharString>::insert(const CCharString&);
