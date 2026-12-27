// Leaf: ??0CCreatureAction_PutDownJugFromFilling@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// CCreatureAction_PutDownJugFromFilling::CCreatureAction_PutDownJugFromFilling(CThingCreatureBase& owner, CThing& jug) -- base CCreatureActionBase(owner, -1.0f, 0.5f, the owner's "FILL_JUG_OUTOF" animation, a zeroed CSoundPair, 0, 0), then the PThingToPutDown intelligent pointer at +0xa8 set to jug
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008441D0, 130 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x01275634 (RTTI
//   .?AVCCreatureAction_PutDownJugFromFilling@@).
// Identity (proven): CCreatureAction_PutDownJugFromFilling::CCreatureAction_PutDownJugFromFilling; evidence: the stored vtable 0x01275634's RTTI names the class; the member pointer's vtable
//   0x01238C6C is CIntelligentPointer<CThing> (RTTI); Ego_r / FableWin.pdb name the constructor ??0CCreatureAction_PutDownJugFromFilling@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z and the member
//   PThingToPutDown (CIntelligentPointer<CThing>, Ego_r +0xb4 = retail +0xa8); literal 0x0127574C = "FILL_JUG_OUTOF".
// Label: the manifest's "CCreatureAction_AddRealObjectToInventory" is propagated across family H026 (seven constructors sharing one shape, differing in the
//   animation literal, the two floats, the vtable and the member pointer's vtable); the landed G013 model
//   0x00843700 (CCreatureAction_PickUpGenericBox) is the same shape.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0 and ~CCharString 0x0099EAE0 (the literal's conversion
//   temporary), GetAnimationFromName 0x006924B0 (`__fastcall`: ecx owner, edx name; descriptive name),
//   CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&,
//   long, long) 0x00693B30 (PDB), CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90.
// Layout: retail CCreatureActionBase is 0xa8 bytes (Ego_r 0xb4), so PThingToPutDown sits at +0xa8. Class:
//   engine/CCreatureAction_PutDownJugFromFilling.h.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_TAVERN_FILL_JUG_PASS30
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PutDownJugFromFilling.h"
CCreatureAction_PutDownJugFromFilling::CCreatureAction_PutDownJugFromFilling(CThingCreatureBase& owner, CThing& jug)
    : CCreatureActionBase(owner, -1.0f, 0.5f, GetRandomAnimFromName(owner, "FILL_JUG_OUTOF"), CSoundPair(), 0, 0)
    , PThingToPutDown(&jug)
{
}
