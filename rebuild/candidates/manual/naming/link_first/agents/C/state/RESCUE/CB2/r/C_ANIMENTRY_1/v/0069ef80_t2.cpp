// CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(CThingCreatureBase&, const CCharString&, CCreatureActionBase*, long)
//   -- base CCreatureActionBase(creature, -1, 0, CAnimationEntry(GetRandomAnimFromName(creature, animation), 0), CSoundPair(), priority, 0), then
//   PFollowUpAction(followUp) (CCountedPointer<CCreatureActionBase>, +0xA8), vtable 0x0125C83C
// Leaf: ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069EF80, length 216 bytes, `ret 10h`.
// Name (agent DEF8, 2026-12-06, PRIORITY def10): Ego_r.pdb (0x006C3C10) + FableWin.pdb (0x0220FF20) name sets; reloc_bindings binds this spelling at
//   0x0069EF80 (witness 0x0069F060). Was the pointer form ??0...@@QAE@PAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z (no Leaf
//   line) over row-local CCharString / CSoundPair / CAnimationEntry / CCreatureActionBase / CCountedPointer models with a `v00` vftable.
// Port: the shared engine/CCreatureAction_SheatheItemToInventory.h (ctor declared there; R1: FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR,
//   as the landed 0x0048C950) over engine/CCreatureActionBase.h, with the prelude of the landed sibling 0x0069F0F0
//   CCreatureAction_UnsheatheItemFromInventory ctor (same body shape; callee 0x006924B0 ?GetRandomAnimFromName@CCreatureActionBase@@KI..., bound).
// TU (agent DEF10, 2026-12-06, run sheatheG; DEF9 landing ruling 5): this TU stores vftable 0x0125C83C, so VC7.1 emits slot 0
//   ??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z (0x006A08F0) here as a pick-any COMDAT. It expands PFollowUpAction's counted-pointer
//   release inline (retail's 96 bytes) only when the implicit ~CCreatureAction_SheatheItemToInventory is also instantiated in the TU; without
//   that it calls ~CCountedPointer out of line (43 bytes, NEQ at 0x006A08F0, NF532-4). The emitter below destroys by name (the landed
//   0x0048C950 DestroyOne form, in an anonymous namespace so the object gains no external symbol); it is scaffolding, never called, ungraded.
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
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
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR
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
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"

CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, const CCharString& animation,
        CCreatureActionBase* followUp, long priority)
    : CCreatureActionBase(creature, -1.0f, 0.0f, CAnimationEntry(GetRandomAnimFromName(creature, animation), 0), CSoundPair(), priority, 0)
    , PFollowUpAction(followUp)
{
}

namespace {
// Emission helper: destroying the object by name instantiates the implicit destructor in this TU (see TU above).
void DestroyOne(CCreatureAction_SheatheItemToInventory* object)
{
    object->CCreatureAction_SheatheItemToInventory::~CCreatureAction_SheatheItemToInventory();
}
}
