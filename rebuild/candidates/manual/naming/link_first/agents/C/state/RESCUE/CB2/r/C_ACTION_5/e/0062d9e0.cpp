// CCreatureAction_GiveItemToThing::CCreatureAction_GiveItemToThing(CThingCreatureBase& creature, CThing& receivingThing, CThing& itemBeingGiven) -- a creature action playing a random STANDARD_GIVE_OBJECT animation (base: no time limit, 0.75 blend, zeroed sound pair), holding intelligent pointers to the receiver and the item
// Leaf: ??0CCreatureAction_GiveItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062D9E0, 161 bytes, thiscall, `ret 0Ch`; vtable 0x0125919C
//   (.?AVCCreatureAction_GiveItemToThing@@).
// Identity (proven): Ego_r.pdb / FableWin.pdb ??0CCreatureAction_GiveItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z
//   (three references, `ret 0Ch`), storing that class's RTTI vtable; Ego_r.pdb members PReceivingThing / PItemBeingGiven
//   (CIntelligentPointer<CThing>, the last two members, here at +0xA8 / +0xB0 after the 0xA8-byte retail base).
// Callees: CCharString(const char*, long) 0x0099EBF0 ("STANDARD_GIVE_OBJECT" 0x012592B4, -1), CCreatureActionBase::
//   GetRandomAnimFromName(const CThingCreatureBase&, const CCharString&) 0x006924B0 (protected static __fastcall: it pushes
//   1 and calls the creature's own GetRandomAnimFromName), CCreatureActionBase(CThingCreatureBase&, float, float, const
//   CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30, ~CCharString 0x0099EAE0, CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90 (inline CIntelligentPointer<CThing>(CThing*): base ctor,
//   vtable 0x01238C6C, SetPItem).
// Label correction: catalogued as "CCreatureAction_GiveItemToThing" with a gap-scan module; the landed
//   PickUpThingAtTable ctor 0x008440C0 binds 0x006924B0 as GetTableAnimation(CThingCreatureBase*, long) (NAME_FIXES.tsv).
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
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GIVEITEMTOTHING_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GiveItemToThing.h"
CCreatureAction_GiveItemToThing::CCreatureAction_GiveItemToThing(CThingCreatureBase& creature, CThing& receiving_thing, CThing& item)
    : CCreatureActionBase(creature, -1.0f, 0.75f, GetRandomAnimFromName(creature, "STANDARD_GIVE_OBJECT"), CSoundPair(), 0, 0)
    , PReceivingThing(&receiving_thing)
    , PItemBeingGiven(&item)
{
}
