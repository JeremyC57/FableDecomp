// Zero the first 3 dword members and return `this`. __fastcall this=ecx.
// Leaf: ??0?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@ABV?$allocator@VCScriptThing@@@1@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00414DE0 of the same function)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptThing.h"
template std::vector<CScriptThing, std::allocator<CScriptThing> >::vector(std::allocator<CScriptThing> const&);
