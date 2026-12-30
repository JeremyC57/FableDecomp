// Leaf: ??0?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@@std@@QAE@ABU?$less@VCCharString@@@1@ABV?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@1@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EScriptActiveStatus.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<CCharString, pair<CCharString const, EScriptActiveStatus>, _Select1st<pair<CCharString const, EScriptActiveStatus> >, less<CCharString>, allocator<pair<CCharString const, EScriptActiveStatus> > >::_Rb_tree(const less<CCharString>&, const allocator<pair<CCharString const, EScriptActiveStatus> >&);
}
