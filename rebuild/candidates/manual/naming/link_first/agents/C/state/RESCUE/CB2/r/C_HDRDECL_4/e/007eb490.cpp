// CCreatureAction_PlayerInteractionViewQuests::CCreatureAction_PlayerInteractionViewQuests(CThingCreatureBase& owner, CThing* target) -- base CCreatureActionBase(owner, -1.0, 0.0, the owner's "" animation, a zeroed CSoundPair, 0, 0), then the PTarget intelligent pointer at +0xa8 set to the target
// Leaf: ??0CCreatureAction_PlayerInteractionViewQuests@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB490, 144 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x01270E7C
//   (RTTI .?AVCCreatureAction_PlayerInteractionViewQuests@@).
// Identity: the stored vtable's RTTI names the class; Ego_r / FableWin.pdb name set
//   `??0CCreatureAction_PlayerInteractionViewQuests@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z`. Family G013 (10 constructors sharing one
//   shape, differing in the animation-name literal and the vtable); the manifest label "CCreatureAction_AddRealObjectToInventory" is propagated.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0 and ~CCharString 0x0099EAE0 (the implicit conversion
//   temporary of the literal, built before any argument is pushed and destroyed after the base call), the
//   owner's animation lookup 0x006924B0 (`__fastcall`: ecx owner, edx name; descriptive name), CCreatureActionBase::
//   CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30
//   (PDB), CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::SetPItem(CBaseObject*)
//   0x00A01B90; string literal 0x0122D70E (""); CIntelligentPointer<CThing> vtable 0x01238C6C.
// Layout: retail CCreatureActionBase is 0xa8 bytes (Ego_r 0xb4: its STLport containers are 4 bytes shorter each), so
//   PTarget (Ego_r +0xb4) sits at +0xa8. Local model: the generated engine headers carry the flattened Ego_r layout.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayerInteractionViewQuests.h"
CCreatureAction_PlayerInteractionViewQuests::CCreatureAction_PlayerInteractionViewQuests(CThingCreatureBase& owner, CThing* target)
    : CCreatureActionBase(owner, -1.0f, 0.0f, GetRandomAnimFromName(owner, ""), CSoundPair(), 0, 0)
    , PTarget(target)
{
}
