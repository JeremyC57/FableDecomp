// std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::begin() -- STLport 4.6: the leftmost node of the header, returned as an iterator through the result pointer
// Leaf: ?begin@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD2790.
// Name: the map type is the one of its neighbours, operator[] 0x00CD3D2E and _Rb_tree::_M_erase 0x00CD344A; the landed callers bind this name here.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"

template std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::iterator std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::begin();
