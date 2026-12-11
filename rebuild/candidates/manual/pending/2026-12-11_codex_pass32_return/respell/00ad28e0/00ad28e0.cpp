// Leaf: ?insert_unique@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAE?AU?$_Rb_tree_iterator@KU?$_Nonconst_traits@K@std@@@2@U32@ABK@Z
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_map.h"

namespace std {
typedef _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> > IndexTree;
template IndexTree::iterator IndexTree::insert_unique(IndexTree::iterator, const unsigned long&);
}
