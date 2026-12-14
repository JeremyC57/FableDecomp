// Flags: /O2 /Oy /W3
// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Const_traits@U?$pair@$$CBKJ@std@@@2@@2@ABK@Z
#define FABLE_RETAIL_STLP_ULONG_LONG_MFIND_SIZE_PASS28
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long,long> EffectValue;
typedef std::_Rb_tree<unsigned long,EffectValue,std::_Select1st<EffectValue>,
    std::less<unsigned long>,std::allocator<EffectValue> > EffectTree;

template EffectTree::const_iterator EffectTree::find(const unsigned long&) const;
