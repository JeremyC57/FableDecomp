#pragma optimize("s", on)
// Leaf: ?_M_create_node@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@2@ABU?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@2@@Z
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EScriptActiveStatus.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<CCharString, pair<CCharString const, EScriptActiveStatus>, _Select1st<pair<CCharString const, EScriptActiveStatus> >, less<CCharString>, allocator<pair<CCharString const, EScriptActiveStatus> > >::_Link_type _Rb_tree<CCharString, pair<CCharString const, EScriptActiveStatus>, _Select1st<pair<CCharString const, EScriptActiveStatus> >, less<CCharString>, allocator<pair<CCharString const, EScriptActiveStatus> > >::_M_create_node(const pair<CCharString const, EScriptActiveStatus>&);
}
