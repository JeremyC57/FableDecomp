// std::map<CWideString, bool>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@VCWideString@@_NU?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00486055, 25 bytes, compiled for size; calls at 0x0047E060 in 0x0047DF8A (CTCInGameMenu::Signatures) and at 0x00595496 in 0x005953E2 (CFrontEndManager::Signatures).
// Name: FableWin.pdb and Ego_d.pdb. Callee: the tree constructor 0x00485AC5.
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template std::map<CWideString, bool, std::less<CWideString>, std::allocator<std::pair<const CWideString, bool> > >::map();
