// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, ..>::clear() -- STLport 4.6 _tree.h: erase from the root, reset the header
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453630, size-optimised unit.
// Identity: the map<CCharString, EGameAction> of CPersistContext::TransferMap 0x0047550F (mode 4: map.clear()).
// Was CTCCarryable::OnKill on a local node struct.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)
enum EGameAction { EGameAction_Force32 = 0x7fffffff };
typedef std::pair<const CCharString, EGameAction> CActionEntry;
typedef std::_Rb_tree<CCharString, CActionEntry, std::_Select1st<CActionEntry>, std::less<CCharString>, std::allocator<CActionEntry> > CActionTree;
template void CActionTree::clear();
