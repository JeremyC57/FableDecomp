// std::map<CWideString, bool>::map() -- STLport 4.6 _map.h: an empty map
// Leaf: ??0?$map@VCWideString@@_NU?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00486055, 25 bytes, `ret`, compiled for size. Calls at 0x0047E060 (CTCInGameMenu::CTCInGameMenu) and 0x00595496 in 0x005953E2.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The instance is that of the landed 0x00485AEF, 0x00485E45 and 0x004857E0.
// Callee: _Rb_tree 0x00485AC5.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

template std::map<CWideString, bool>::map();
