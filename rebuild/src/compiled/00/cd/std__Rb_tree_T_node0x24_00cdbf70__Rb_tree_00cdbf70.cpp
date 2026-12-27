// std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map() -- the empty cast map: a head node of 0x24 bytes, coloured red, that points to itself.
// Leaf: ??0?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDBF70, 54 bytes.
// Callees: malloc 0x00BFEA0E (STLport's allocator).
// The destructor of the same map is 0x00CDBFB0. Until 2026-12-27 this row had a local tree class with a made-up name.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/fable_script_cutscene.h"
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> Cast;

template Cast::map();
