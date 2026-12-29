// std::_Rb_tree<CCharString, std::pair<CCharString const, EGameAction>, ..>::~_Rb_tree() -- the tree of std::map<CCharString, EGameAction>: clear the nodes (clear 0x00453630, called) and free the header node
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004543C6, 23 bytes.
// Form: as row 0x004DD118 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/EGameAction.h"
#pragma optimize("s", on)
template std::_Rb_tree<CCharString, std::pair<CCharString const, EGameAction>, std::_Select1st<std::pair<CCharString const, EGameAction> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, EGameAction> > >::~_Rb_tree();
