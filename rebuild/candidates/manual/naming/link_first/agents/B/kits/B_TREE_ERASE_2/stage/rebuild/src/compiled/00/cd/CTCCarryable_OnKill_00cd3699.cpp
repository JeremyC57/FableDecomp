// std::_Rb_tree<CCharString, pair<CCharString const, CScriptGameResourceObjectScriptedThingBase> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3699, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x00CBFB7D binds exactly this name; its callee 0x00CD344A is landed as this tree's _M_erase.
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "fable_string.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY   // 00CD344A has its own row
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<CCharString, std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>, std::_Select1st<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase> > >::clear();
