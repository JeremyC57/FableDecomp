// Zero the first 3 dword members and return `this`. __fastcall this=ecx.
// Leaf: ??0?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@QAE@ABV?$allocator@UCScreenFilterSThingByPass@@@1@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00414DE0 of the same function)
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::vector<CScreenFilterSThingByPass, std::allocator<CScreenFilterSThingByPass> >::vector(std::allocator<CScreenFilterSThingByPass> const&);
