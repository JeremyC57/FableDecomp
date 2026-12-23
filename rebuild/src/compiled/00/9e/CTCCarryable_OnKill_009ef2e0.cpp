// std::map<char, CCharString>::clear() -- STLport 4.6 _map.h clear(): _M_t.clear() expanded (erase the tree, reset the header, zero the count)
// Leaf: ?clear@?$map@DVCCharString@@U?$less@D@std@@V?$allocator@U?$pair@$$CBDVCCharString@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EF2E0; unreferenced in retail (no call, no data).
// Identity: it calls 0x009EECC0, the _M_erase of the tree of std::map<char, CCharString> (landed 0x009EECC0, 0x009EF430 and 0x009EF8B0; CConsole::KeyBindingMap).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x009EEF90 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009EECC0
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::map<char, CCharString>::clear();
