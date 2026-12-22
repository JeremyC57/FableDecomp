// std::_Rb_tree<CWideString, pair<CWideString const, bool> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00485AEF, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x004804DE, 0x004830A1, 0x00485E45 and 0x005958F5 bind exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "fable_string.h"
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<CWideString, std::pair<CWideString const, bool>, std::_Select1st<std::pair<CWideString const, bool> >, std::less<CWideString>, std::allocator<std::pair<CWideString const, bool> > >::clear();
