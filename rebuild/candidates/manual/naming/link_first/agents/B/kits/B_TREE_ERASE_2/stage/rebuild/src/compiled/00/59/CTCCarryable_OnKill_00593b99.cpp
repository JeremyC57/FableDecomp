// std::_Rb_tree<CDateAndTime, pair<CDateAndTime const, CWideString> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00593B99, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x005940D5 binds exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@T@@QAEXXZ.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#include "fable_string.h"
#include "engine/CDateAndTime.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<CDateAndTime, std::pair<CDateAndTime const, CWideString>, std::_Select1st<std::pair<CDateAndTime const, CWideString> >, std::less<CDateAndTime>, std::allocator<std::pair<CDateAndTime const, CWideString> > >::clear();
