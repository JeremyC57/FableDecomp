// CTCTrapBase::SetThingAsImmune(CThing&) -- appends an intelligent pointer to the thing to the trap's ImmuneThings vector
// Leaf: ?SetThingAsImmune@CTCTrapBase@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078839A, length 41 bytes. Frame-pointer size TU (`push ebp ; mov ebp,esp`,
// `push dword ptr [ebp+8]` pass-through, `leave`): `optimize("y",off)` + `("s",on)`.
// Callees: CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CThing*) @ 0x004A96F0, vector<CIntelligentPointer<CThing> >::
// push_back(const T&) @ 0x004AD520, ~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: the bare temporary `CIntelligentPointer<CThing>(&thing)` lives in the 8-byte frame (`push ecx ; push ecx`) and the
// constructor's returned `this` (eax) is pushed straight into push_back; the temporary dies after the call.
// Layout: engine/CTCTrapBase.h (HitThings +0x0C, ImmuneThings +0x18).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCTRAPBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCTrapBase.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

void CTCTrapBase::SetThingAsImmune(CThing& thing)
{
    ImmuneThings.push_back(CIntelligentPointer<CThing>(&thing));
}
