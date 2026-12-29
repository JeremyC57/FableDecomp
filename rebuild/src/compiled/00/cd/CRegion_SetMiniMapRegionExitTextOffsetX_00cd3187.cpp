// std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::find(const CCharString&) -- STLport 4.6: the find of the tree
// Leaf: ?find@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3187. Callee: _Rb_tree::_M_find 0x00CD2B86.
// Name: the map type is the one of its neighbours, operator[] 0x00CD3D2E and _Rb_tree::_M_erase 0x00CD344A; the landed callers bind this name here.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"

template std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::iterator std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::find(const CCharString&);
