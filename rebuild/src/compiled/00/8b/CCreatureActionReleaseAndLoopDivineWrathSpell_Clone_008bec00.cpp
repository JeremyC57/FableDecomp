// Leaf: ?Clone@CCreatureAction_ReleaseAndLoopDivineWrathSpell@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_ReleaseAndLoopDivineWrathSpell::Clone() -- new CCreatureAction_ReleaseAndLoopDivineWrathSpell(*this) with the implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BEC00, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x114 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_ReleaseAndLoopDivineWrathSpell::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x0062F3B0 plus this class's vtable store
// (0x0127EB7C, named through rtti-vtables.tsv). sizeof = 0x114. One of 196 bodies of this shape.
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model (stand-in base, non-virtual
//   non-const Clone returning CCombatActionBase*) replaced by the shared engine/CCreatureAction_ReleaseAndLoopDivineWrathSpell.h, opt-ins FABLE_RETAIL_CCREATUREACTION_RELEASEANDLOOPDIVINEWRATHSPELL_VIRTUAL_MODEL FABLE_RETAIL_BASE_OBJECT FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CCREATUREACTIONBASE FABLE_RETAIL_KRAKEN_ROAR FABLE_RETAIL_CCREATUREACTION_BUILDUPDIVINEWRATHSPELL_VIRTUAL_MODEL
//   on the landed 0x00961A70 Clone prelude (NF425 / NF427); defined on the real class as the header declares it (virtual const, returns
//   CCreatureActionBase*: the RTTI slot name of this address, PDB spelling ?Clone@CCreatureAction_ReleaseAndLoopDivineWrathSpell@@UBEPAVCCreatureActionBase@@XZ).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_RELEASEANDLOOPDIVINEWRATHSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPDIVINEWRATHSPELL_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_ReleaseAndLoopDivineWrathSpell.h"

CCreatureActionBase* CCreatureAction_ReleaseAndLoopDivineWrathSpell::Clone() const
{
    return new CCreatureAction_ReleaseAndLoopDivineWrathSpell(*this);
}
