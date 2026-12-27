// CCreatureAction_SheatheItemToInventory::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the
//   implicit ~CCreatureAction_SheatheItemToInventory (PFollowUpAction's CCountedPointer release, inline, then ~CCreatureActionBase), then
//   operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z
// Agent DEF9 (2026-12-06, run sheatheG; NAME_FIXES_QUEUE PRIORITY def11): the self is Ego_d's ??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z
//   (egod_carved_names.tsv, one PDB set, used as proven; FableWin.pdb gives the slot alias ??_E, Ego_r has no line), slot 0 of the RTTI-identified
//   vftable 0x0125C83C. ICF check (PRIORITY def11 "verify the ICF owner"): 0x006A08F0 is referenced by that one vftable dword and by no call / jmp
//   in .text, so it is no fold: one owner. Was ??_GSPairCPhysicsMeshInfoCountedPointer_006a08f0@@QAEPAXI@Z over a local pair model (a label
//   propagated from a body of the same shape); T3 route4-identity (0x006A08F0) names the same class: this run is that identity fix.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A08F0, 96 bytes, thiscall, `ret 4`.
// Model: Option S thin row (agent DEF10, 2026-12-06, run sheatheG, DEF9 landing ruling 5: one unit with the owners): the landed owner
//   0x0069FFD0 (??0CCreatureAction_SheatheItemToInventory, shared engine/CCreatureAction_SheatheItemToInventory.h, R1 IMPLICIT_DTOR) stores the
//   vptr, so its TU emits the vftable and this slot-0 ??_G as a pick-any COMDAT. The owner TUs 0x0069FFD0 / 0x0069EF80 now also instantiate the
//   implicit destructor (their DestroyOne emitter, this run), so every landed copy of this ??_G expands the counted-pointer release inline as
//   retail does (96 bytes; 43 bytes calling ~CCountedPointer without it). A delete-new harness (0x0062E0B0 form) gains NEQ copy-ctor COMDATs
//   at 0x0062EBC0 / 0x006A0C50 (pk), so not used.
// CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(CThingCreatureBase&, CCreatureActionBase*, long) -- base
//   CCreatureActionBase(creature, -1, 0.55, CAnimationEntry(GetRandomAnimFromName(creature, GetAnimationToUse(creature)), 4), CSoundPair(), priority, 150),
//   then PFollowUpAction(followUp) (+0xA8), vtable 0x0125C83C
// Leaf: ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069FFD0, length 240 bytes, `ret 0Ch`. Callees: GetAnimationToUse 0x0069F3E0
//   (?GetAnimationToUse@CCreatureAction_SheatheItemToInventory@@CI?AVCCharString@@ABVCThing@@@Z, Ego_r + FableWin; declared in the shared header),
//   ?GetRandomAnimFromName@CCreatureActionBase@@KI... 0x006924B0, CAnimationEntry transition ctor 0x005DEC70, CCreatureActionBase anim ctor 0x00693B30.
// Name (agent DEF8, 2026-12-06, PRIORITY def9): Ego_r.pdb + FableWin.pdb name sets; reloc_bindings binds this spelling at 0x0069FFD0 (witness
//   0x00692F30). Was the pointer form ??0...@@QAE@PAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z over row-local models; its three pointer-form
//   binders (0x006DD980, 0x007ECE60, 0x007EDCD0) are respelt in this run (DEF7 ruling 2: one unit).
// Port: the shared engine/CCreatureAction_SheatheItemToInventory.h (declares this ctor and GetAnimationToUse) with the R1 IMPLICIT_DTOR opt-in, over
//   the prelude of the landed sibling 0x0069F0F0 (as 0x0069EF80, runs/sheathe2).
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

CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, CCreatureActionBase* followUp, long priority)
    : CCreatureActionBase(creature, -1.0f, 0.55f, CAnimationEntry(GetRandomAnimFromName(creature, GetAnimationToUse(creature)), 4), CSoundPair(), priority, 150)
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
