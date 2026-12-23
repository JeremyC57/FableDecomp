// std::_Rb_tree of std::map<char, CCharString>::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@DU?$pair@$$CBDVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBDVCCharString@@@std@@@2@U?$less@D@2@V?$allocator@U?$pair@$$CBDVCCharString@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EEF90; unreferenced in retail (no call, no data).
// Identity: it calls 0x009EECC0, the _M_erase of the tree of std::map<char, CCharString> (landed 0x009EECC0, 0x009EF430 and 0x009EF8B0; CConsole::KeyBindingMap).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x009EF2E0 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009EECC0
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::pair<const char, CCharString> Value;
template void std::_Rb_tree<char, Value, std::_Select1st<Value>, std::less<char>, std::allocator<Value> >::clear();
