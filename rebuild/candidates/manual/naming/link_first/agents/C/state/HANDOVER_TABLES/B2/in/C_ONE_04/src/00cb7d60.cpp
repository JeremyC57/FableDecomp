// CScriptBase::IsEntityScriptBound(const CCharString& name) const -- true when an entity script is bound under this name
// Leaf: ?IsEntityScriptBound@CScriptBase@@QBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB7D60, length 61 bytes.
// Callees: LowerBound of the map EntityScriptBindings 0x00CBA1F0, CCharString::FastCompare 0x009E6530 (the map's order), both inside the expanded Find.
// Shape: Find reads end() once, right after the LowerBound call (`mov esi,[esi+4]`); the caller then compares with a fresh end()
//   (`mov ecx,[ebx+1Ch]`) and answers with `xor eax,eax ; setne al`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"

bool CScriptBase::IsEntityScriptBound(const CCharString& name) const
{
    return EntityScriptBindings.Find(name) != EntityScriptBindings.end();
}
