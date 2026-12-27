// Leaf: ??0CCreatureAction_OpenChest@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z
// CCreatureAction_OpenChest::CCreatureAction_OpenChest(CThingCreatureBase&, CThing&, const CCharString&) -- creature action playing a random loaded animation of the given name (speeds -1.0/1.0, silent sound pair) on the chest it holds
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EE7E0, length 105 bytes, `ret 0Ch`. Vtable 0x0127173C.
// Identity: the stored vtable 0x0127173C is CCreatureAction_OpenChest (rtti-vtables.tsv); the catalog label
//   "CCreatureAction_GetOutOfBed" is propagated. Ego_r.pdb: PChest CIntelligentPointer<CThing> at +0xb4 (PDB
//   CCreatureActionBase 0xb4 bytes, retail 0xa8), so it sits at +0xa8 here; the engine header is not used.
// Callees: GetRandomLoadedAnim (__fastcall: owner in ecx, name in edx; `GetRandomLoadedAnimFromName(name, true)`)
//          @ 0x006924B0, CCreatureActionBase::CCreatureActionBase(owner, float, float, CAnimationEntry*,
//          const CSoundPair&, long, long) @ 0x00693B30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (CIntelligentPointer<CThing> vtable 0x01238C6C).
// Shape: one zero register (eax) serves the two trailing long zeros and the CSoundPair temporary's inline
//   constructor; the name reference argument is loaded into edx first; after the base call and the vtable store the
//   PChest member runs its out-of-line base constructor, its vtable store and SetPItem(chest) (inline converting ctor).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
#define FABLE_RETAIL_VT_CCREATUREACTION_OPENCHEST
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
#define FABLE_RETAIL_CCREATUREACTION_OPENCHEST
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_OpenChest.h"
CCreatureAction_OpenChest::CCreatureAction_OpenChest(CThingCreatureBase& owner, CThing& chest, const CCharString& animation)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, animation), CSoundPair(), 0, 0)
    , PChest(&chest)
{
}
