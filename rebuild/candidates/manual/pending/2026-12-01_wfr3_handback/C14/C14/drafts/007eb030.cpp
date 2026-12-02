// CCreatureAction_PickupGameObject::CCreatureAction_PickupGameObject(CThingCreatureBase& owner, CThing& object) -- base CCreatureActionBase(owner, 0.05f, 1.0f, the owner's "STANDARD_CAST" animation, a zeroed CSoundPair, 0, 0), then the PObject intelligent pointer at +0xa8 set to object
// Leaf: ??0CCreatureAction_PickupGameObject@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB030, 130 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x01270C3C (RTTI
//   .?AVCCreatureAction_PickupGameObject@@).
// Identity (proven): CCreatureAction_PickupGameObject::CCreatureAction_PickupGameObject; evidence: the stored vtable 0x01270C3C's RTTI names the class; the member pointer's vtable
//   0x01238C6C is CIntelligentPointer<CThing> (RTTI); Ego_r / FableWin.pdb name the constructor ??0CCreatureAction_PickupGameObject@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z and the member
//   PObject (CIntelligentPointer<CThing>, Ego_r +0xb4 = retail +0xa8); literal 0x0125915C = "STANDARD_CAST".
// Label: the manifest's "CCreatureAction_AddRealObjectToInventory" is propagated across family H026 (seven constructors sharing one shape, differing in the
//   animation literal, the two floats, the vtable and the member pointer's vtable); the landed G013 model
//   0x00843700 (CCreatureAction_PickUpGenericBox) is the same shape.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0 and ~CCharString 0x0099EAE0 (the literal's conversion
//   temporary), CCreatureActionBase::GetRandomAnimFromName 0x006924B0 (protected static `__fastcall`: ecx creature, edx name; Ego_r / FableWin),
//   CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&,
//   long, long) 0x00693B30 (PDB), CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90.
// Layout: retail CCreatureActionBase is 0xa8 bytes (Ego_r 0xb4), so PObject sits at +0xa8.
// Port (wfr3 C14, u23): the row-local CCreatureActionBase / CCreatureAction_PickupGameObject / CThingCreatureBase / CSoundPair views and the
//   made-up free __fastcall GetAnimationFromName(CThingCreatureBase*, const CCharString&) become engine/CCreatureActionBase.h
//   (FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR: the 0x00693B30 ctor and the protected static GetRandomAnimFromName 0x006924B0, the PDB
//   ?GetRandomAnimFromName@CCreatureActionBase@@KIABVCAnimationEntry@@ABVCThingCreatureBase@@ABVCCharString@@@Z),
//   engine/CCreatureAction_PickupGameObject.h (FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT, as the landed 0x007EB2B0) and engine/CSoundPair.h.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT
#include "fable_string.h"
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
#include "engine/CSoundPair.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PickupGameObject.h"

CCreatureAction_PickupGameObject::CCreatureAction_PickupGameObject(CThingCreatureBase& creature, CThing& object)
    : CCreatureActionBase(creature, 0.05f, 1.0f, GetRandomAnimFromName(creature, "STANDARD_CAST"), CSoundPair(), 0, 0)
    , PObject(&object)
{
}
