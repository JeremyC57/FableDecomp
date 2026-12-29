// CHitParameters::GetPHitMaterialDef() const -- returns PHitMaterialDef (+0x4c) by value: the pointer goes into the hidden result and gains a reference
// Leaf: ?GetPHitMaterialDef@CHitParameters@@QBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083AF60, 19 bytes. No callees.
// Shape: CDefPointer<T> has a user copy constructor, so the result goes through the hidden pointer ([esp+4]);
// the inline copy constructor stores the pointer first and then bumps the def's reference count at +4 when it is
// non-null (`mov [eax],ecx ; je ; inc dword ptr [ecx+4]`).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CHITPARAMETERS_EFFECTONHIT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CHitParameters.h"
namespace {
CDefPointer<const CMaterialDef> EmitGetPHitMaterialDef(const CHitParameters& parameters)   // emits the inline getter of the shared class; not a retail function
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return parameters.GetPHitMaterialDef();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
}
