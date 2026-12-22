// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, ..>::_M_erase(node*) -- STLport 4.6 _tree.c: free a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451B82, size-optimised unit.
// Identity: called by clear 0x00453630. Was a stand-in named CTextTreeWalkThrough::BuildTreeArray.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)
enum EGameAction { EGameAction_Force32 = 0x7fffffff };
typedef std::pair<const CCharString, EGameAction> CActionEntry;
typedef std::_Rb_tree<CCharString, CActionEntry, std::_Select1st<CActionEntry>, std::less<CCharString>, std::allocator<CActionEntry> > CActionTree;
template void CActionTree::_M_erase(std::_Rb_tree_node<CActionEntry>*);
