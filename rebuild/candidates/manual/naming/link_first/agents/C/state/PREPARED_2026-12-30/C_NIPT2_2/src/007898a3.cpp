// CTCDPhysicalObstruction::SetThingToIgnoreObstruction(CThing*) -- appends an intelligent pointer to the thing to the ThingsToIgnoreObstruction vector at +0x2C
// Leaf: ?SetThingToIgnoreObstruction@CTCDPhysicalObstruction@@QAEXPAVCThing@@@Z
// Name fix (NF382): was CTCTrapBase::SetThingAsImmune (its own body is 0x0078839A, ImmuneThings at +0x18). The retail callers
//   CTCTrapBase::Trigger 0x00788229, CCreatureAction_BanditKingLunge::FinishAction 0x008C8C30, CAIStateGroup_JackDragon::UpdateHover
//   0x00951FB0 and CAIStateGroup_JackOfBladesStage1::Update 0x00975BB0 call SetThingToIgnoreObstruction in Ego_r (FableWin for the
//   BanditKingLunge one); Ego_r tc_trap.obj defines it with 41 bytes, as here, and its CTCDPhysicalObstruction layout puts
//   ThingsToIgnoreObstruction (vector<CIntelligentPointer<CThing> >) at +0x2C. The argument is a pointer (same bytes as a reference).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007898A3, length 41 bytes. Frame-pointer size TU (`push ebp ; mov ebp,esp`,
// `push dword ptr [ebp+8]` pass-through, `leave`): `optimize("y",off)` + `("s",on)`.
// Form: an inline member, tcd_physical_obstruction.hpp line 29 (line records of FableWin.pdb).
// Callees: CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CThing*) @ 0x004A96F0, vector<CIntelligentPointer<CThing> >::
// push_back(const T&) @ 0x004AD520, ~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: the bare temporary `CIntelligentPointer<CThing>(thing)` in the 8-byte frame, the constructor's returned `this` (eax)
// pushed straight into push_back; the temporary dies after the call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCDPhysicalObstruction.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

inline void CTCDPhysicalObstruction::SetThingToIgnoreObstruction(CThing* thing)
{
    ThingsToIgnoreObstruction.push_back(CIntelligentPointer<CThing>(thing));
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCDPhysicalObstruction::* ReferenceSetThingToIgnoreObstruction())(CThing*)
{
    return &CTCDPhysicalObstruction::SetThingToIgnoreObstruction;
}
}
