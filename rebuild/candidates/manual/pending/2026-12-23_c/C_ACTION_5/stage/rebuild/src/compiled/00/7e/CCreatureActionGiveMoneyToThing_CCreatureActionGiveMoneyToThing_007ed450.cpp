// CCreatureAction_GiveMoneyToThing::CCreatureAction_GiveMoneyToThing(CThingCreatureBase*, CThing*, long) -- creature action playing a random loaded "GIVE_MONEY" animation (speeds -1.0/0.75, silent sound pair) that hands an amount of money to a receiver
// Leaf: ??0CCreatureAction_GiveMoneyToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@J@Z
// NF95 (2026-11-19, q11253): the lookup is the PDB protected static CCreatureActionBase::GetRandomAnimFromName 0x006924B0 (Ego_r.pdb
//   0x00518E00 / FableWin.pdb 0x01DB7950; was the free stand-in GetRandomLoadedAnim); the base constructor takes the PDB references
//   (??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007ED450, length 140 bytes, `ret 0Ch`. Vtable 0x0127139C.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetRandomLoadedAnim (__fastcall: owner in ecx,
//          name in edx) @ 0x006924B0, CCreatureActionBase::CCreatureActionBase(owner, float, float, CAnimationEntry*,
//          const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0,
//          CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90
//          (CIntelligentPointer<CThing> vtable 0x01238C6C).
// Shape: the implicit literal temporary is built first and re-addressed with `lea`; with a non-zero second speed one
//   eax zero serves the two long pushes and the CSoundPair constructor; after the string dies: vtable store,
//   PReceivingThing (base ctor, vtable, SetPItem(receiver)) and the Amount initialiser from the third argument slot.
// Layout: Ego_r.pdb puts PReceivingThing/Amount at +0xb4/+0xbc (PDB CCreatureActionBase 0xb4 bytes, retail 0xa8):
//   +0xa8/+0xb0 here; no engine header exists for this class.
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GiveMoneyToThing.h"
CCreatureAction_GiveMoneyToThing::CCreatureAction_GiveMoneyToThing(CThingCreatureBase& creature, CThing& receiving_thing, long amount)
    : CCreatureActionBase(creature, -1.0f, 0.75f, GetRandomAnimFromName(creature, "GIVE_MONEY"), CSoundPair(), 0, 0)
    , PReceivingThing(&receiving_thing)
    , Amount(amount)
{
}
