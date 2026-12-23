// Leaf: ?insert@?$map@VCCharString@@W4EScriptActiveStatus@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@2@@Z
#pragma optimize("s", on)
class CCharString;
#include "engine/EScriptActiveStatus.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace std {
template map<CCharString, EScriptActiveStatus>::iterator
    map<CCharString, EScriptActiveStatus>::insert(map<CCharString, EScriptActiveStatus>::iterator, const map<CCharString, EScriptActiveStatus>::value_type&);
}
