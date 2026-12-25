// CCreatureAction_ShowItemToThing::CCreatureAction_ShowItemToThing(CThingCreatureBase& owner, CThing& receiver, CThing& item) -- the base action on the owner's random loaded "STANDARD_SHOW_OBJECT" animation (speeds -1.0 / 0.75, empty sound pair, flags 0 / 0), then the two intelligent pointers PReceivingThing and PItemBeingShown attached to the receiver and the item
// Leaf: ??0CCreatureAction_ShowItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007ED780, 161 bytes, thiscall, `ret 0Ch`, returns this. Vtable 0x012714C4.
// Identity (proven): the vtable it stores (0x012714C4) has the RTTI .?AVCCreatureAction_ShowItemToThing@@ (slot 0 the landed
//   ??_G 0x007ED830, slot 11 the landed Clone 0x007ED9F0); Ego_r.pdb / FableWin.pdb hold
//   ??0CCreatureAction_ShowItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z (three reference arguments = `ret 0Ch`);
//   the literal 0x012715DC is "STANDARD_SHOW_OBJECT"; its only caller is 0x007ED900.
// Label: the manifest's "CCreatureAction_GiveItemToThing::CCreatureAction_GiveItemToThing" is propagated (same signature,
//   different vtable / literal).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCreatureActionBase::GetRandomAnimFromName(const
//   CThingCreatureBase&, const CCharString&) 0x006924B0 (protected static __fastcall, PDB), CCreatureActionBase::
//   CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::~CCharString() 0x0099EAE0, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90; vtable CIntelligentPointer<CThing> 0x01238C6C.
// Layout: Ego_r.pdb CCreatureAction_ShowItemToThing ends with PReceivingThing / PItemBeingShown (CIntelligentPointer<CThing>);
//   retail CCreatureActionBase is 0xA8 bytes, so they sit at +0xA8 / +0xB0 (the landed copy ctor 0x007EDA20 agrees).
// Shape: the landed YellOverHere ctor 0x008421E0 (literal temporary first, one eax zero for the two longs and the sound
//   pair) followed by the landed GiveMoneyToThing pointer member (base ctor, vtable, SetPItem).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_SHOWITEMTOTHING_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ShowItemToThing.h"
CCreatureAction_ShowItemToThing::CCreatureAction_ShowItemToThing(CThingCreatureBase& creature, CThing& receiving_thing, CThing& item)
    : CCreatureActionBase(creature, -1.0f, 0.75f, GetRandomAnimFromName(creature, "STANDARD_SHOW_OBJECT"), CSoundPair(), 0, 0)
    , PReceivingThing(&receiving_thing)
    , PItemBeingShown(&item)
{
}
