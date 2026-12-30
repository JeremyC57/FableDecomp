// std::_Rb_tree_base<std::pair<const CCharString, EScriptActiveStatus>, ..>::_Rb_tree_base(const allocator&) -- takes the header node of the tree (0x18 bytes)
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@1@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EScriptActiveStatus.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree_base<pair<CCharString const, EScriptActiveStatus>, allocator<pair<CCharString const, EScriptActiveStatus> > >::_Rb_tree_base(const allocator<pair<CCharString const, EScriptActiveStatus> >&);
}
