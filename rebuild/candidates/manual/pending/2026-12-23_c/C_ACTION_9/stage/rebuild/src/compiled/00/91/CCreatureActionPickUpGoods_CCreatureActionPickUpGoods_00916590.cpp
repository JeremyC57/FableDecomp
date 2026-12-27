// Leaf: ??0CCreatureAction_PickUpGoods@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z
// CCreatureAction_PickUpGoods::CCreatureAction_PickUpGoods(CThingCreatureBase*, CThing*, const CCharString&) -- creature action playing a random loaded animation of the given name (speeds -1.0/0.0, silent sound pair) on the goods it picks up
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00916590, length 110 bytes, `ret 0Ch`. Vtable 0x0128FBF4.
// Identity: the stored vtable 0x0128FBF4 is CCreatureAction_PickUpGoods (rtti-vtables.tsv); the catalog label
//   "CCreatureAction_GetOutOfBed" is propagated. Ego_r.pdb: PThingToPickUp CIntelligentPointer<CThing> at +0xb4 (PDB
//   CCreatureActionBase 0xb4 bytes, retail 0xa8), so it sits at +0xa8 here; the engine header is not used.
// Callees: GetRandomLoadedAnim (__fastcall: owner in ecx, name in edx; `GetRandomLoadedAnimFromName(name, true)`)
//          @ 0x006924B0, CCreatureActionBase::CCreatureActionBase(owner, float, float, CAnimationEntry*,
//          const CSoundPair&, long, long) @ 0x00693B30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (CIntelligentPointer<CThing> vtable 0x01238C6C).
// Shape: with the 0.0f speed among the arguments every zero stays an immediate (`push 0` x3 and the two CSoundPair
//   stores; the same source with 1.0f shares one eax zero, see 0x007EE7E0); the name reference argument is loaded into edx first; after the base call and the vtable store the
//   PThingToPickUp member runs its out-of-line base constructor, its vtable store and SetPItem(goods) (inline converting ctor).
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
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_TYPED_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PickUpGoods.h"
CCreatureAction_PickUpGoods::CCreatureAction_PickUpGoods(CThingCreatureBase& owner, CThing& goods, const CCharString& animation)
    : CCreatureActionBase(owner, -1.0f, 0.0f, GetRandomAnimFromName(owner, animation), CSoundPair(), 0, 0)
    , PThingToPickUp(&goods)
{
}
