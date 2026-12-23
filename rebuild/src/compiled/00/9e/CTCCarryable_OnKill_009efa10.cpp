// std::_Rb_tree of std::map<CCharString, CCountedPointer<CConsoleInputBase> >::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EFA10; unreferenced in retail (no call, no data).
// Identity: it calls 0x009EF6E0, the _M_erase of the tree of std::map<CCharString, CCountedPointer<CConsoleInputBase> > (landed 0x009EFF10 and 0x009EFFA0; CConsole::RegisteredConsoleInputs).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x009EFDB0 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009EF6E0
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CConsoleInputBase;

typedef std::pair<const CCharString, CCountedPointer<CConsoleInputBase> > Value;
template void std::_Rb_tree<CCharString, Value, std::_Select1st<Value>, std::less<CCharString>, std::allocator<Value> >::clear();
