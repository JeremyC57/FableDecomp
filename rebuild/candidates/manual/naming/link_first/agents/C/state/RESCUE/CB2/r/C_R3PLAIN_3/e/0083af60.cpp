// CThing::GetPBaseDef() -- return the owner's counted def pointer (+0x4c) by value: copy the pointer into the hidden result and add a reference
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083AF60, 19 bytes. No callees.
// Identity: the catalog label is propagated over byte-identical "return a CDefPointer member" bodies; the retail
// CThing keeps PBaseDef at +0x70 (see 0x004C7B80), so this +0x4c getter belongs to another def-owning class. The
// owner is modelled locally with a descriptive name for the member.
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
#pragma inline_depth(0)
    return parameters.GetPHitMaterialDef();
#pragma inline_depth()
}
}
