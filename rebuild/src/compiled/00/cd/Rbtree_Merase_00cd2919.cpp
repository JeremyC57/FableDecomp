// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@2@@Z
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma inline_recursion(on)
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "engine/EScriptActiveStatus.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString,EScriptActiveStatus> StatusEntry;
typedef std::_Rb_tree<CCharString,StatusEntry,std::_Select1st<StatusEntry>,std::less<CCharString>,std::allocator<StatusEntry> > StatusTree;
template void StatusTree::_M_erase(std::_Rb_tree_node<StatusEntry>*);
template void StatusTree::clear();
template StatusTree::~_Rb_tree();
