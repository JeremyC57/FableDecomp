// Leaf: ??0CCreatureAction_PlayerInteractionGreet@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z
// CCreatureAction_PlayerInteractionGreet::CCreatureAction_PlayerInteractionGreet(CThingCreatureBase& owner, CThing* target) -- base CCreatureActionBase(owner, -1.0, 0.0, the owner's "STANDARD_WAVE" animation, a zeroed CSoundPair, 0, 0), then the PTarget intelligent pointer at +0xa8 set to the target
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062DAD0, 144 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x012592D4
//   (RTTI .?AVCCreatureAction_PlayerInteractionGreet@@).
// Identity: the stored vtable's RTTI names the class; Ego_r / FableWin.pdb name set
//   `??0CCreatureAction_PlayerInteractionGreet@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z`. Family G013 (10 constructors sharing one
//   shape, differing in the animation-name literal and the vtable); the manifest label "CCreatureAction_AddRealObjectToInventory" is propagated.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0 and ~CCharString 0x0099EAE0 (the implicit conversion
//   temporary of the literal, built before any argument is pushed and destroyed after the base call), the
//   owner's animation lookup CCreatureActionBase::GetRandomAnimFromName(const CThingCreatureBase&, const CCharString&) 0x006924B0
//   (protected static `__fastcall`: ecx owner, edx name; Ego_r.pdb / FableWin.pdb), CCreatureActionBase::
//   CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30
//   (PDB), CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90; string literal 0x012593EC ("STANDARD_WAVE"); CIntelligentPointer<CThing> vtable 0x01238C6C.
// Layout: retail CCreatureActionBase is 0xa8 bytes (Ego_r 0xb4: its STLport containers are 4 bytes shorter each), so
//   PTarget (Ego_r +0xb4) sits at +0xa8. Class: engine/CCreatureAction_PlayerInteractionGreet.h.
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
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayerInteractionGreet.h"
CCreatureAction_PlayerInteractionGreet::CCreatureAction_PlayerInteractionGreet(CThingCreatureBase& owner, CThing* target)
    : CCreatureActionBase(owner, -1.0f, 0.0f, GetRandomAnimFromName(owner, "STANDARD_WAVE"), CSoundPair(), 0, 0)
    , PTarget(target)
{
}
