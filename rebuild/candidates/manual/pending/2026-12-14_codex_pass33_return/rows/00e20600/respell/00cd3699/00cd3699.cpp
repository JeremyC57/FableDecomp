// Leaf: ?clear@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEXXZ
// Flags: /O2 /Oy /W3 /d2inlS32
// The actor map holds a CCharString and a scripted handle per node.
// Inline-budget: in a size build /d2inlS31 retains a five-byte forwarding
// call to tree::clear. At 32 it emits the 41-byte cleanup used at 00cd3699.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
template void std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::clear();
