// std::_Rb_tree<EOpinionAttitudeType, pair<EOpinionAttitudeType const, float> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DBA86, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x004E99AE and 0x004ECDAC bind exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, float>, std::_Select1st<std::pair<EOpinionAttitudeType const, float> >, std::less<EOpinionAttitudeType>, std::allocator<std::pair<EOpinionAttitudeType const, float> > >::clear();
