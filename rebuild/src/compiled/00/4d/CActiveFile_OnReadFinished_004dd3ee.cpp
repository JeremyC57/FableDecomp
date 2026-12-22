// std::_Rb_tree<EOpinionAttitudeType, pair<EOpinionAttitudeType const, float> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DD3EE, 23 bytes, compiled for size.
// Identity (best evidence, one source): calls this tree's clear() 0x004DBA86; its caller 0x004E26F1 destroys CShopDef::AttitudeBuyPriceMultiplier and AttitudeSellPriceMultiplier (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?OnReadFinished_9@@YIXPAUCActiveFile@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template std::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, float>, std::_Select1st<std::pair<EOpinionAttitudeType const, float> >, std::less<EOpinionAttitudeType>, std::allocator<std::pair<EOpinionAttitudeType const, float> > >::~_Rb_tree();
