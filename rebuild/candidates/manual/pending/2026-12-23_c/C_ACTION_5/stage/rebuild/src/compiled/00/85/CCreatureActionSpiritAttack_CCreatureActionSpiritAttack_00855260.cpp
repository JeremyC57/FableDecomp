// CCreatureAction_SpiritAttack::CCreatureAction_SpiritAttack(const CCreatureAction_SpiritAttack& other) -- the member-wise copy constructor (reached from Clone): the CCreatureActionBase copy, the own vtable, then the two intelligent pointers PTarget and PParticleEmitter re-attached to the source's pointees
// Leaf: ??0CCreatureAction_SpiritAttack@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855260, 105 bytes (+ int3 padding to 112), thiscall, `ret 4`, returns this.
// Identity (proven): CCreatureAction_SpiritAttack::CCreatureAction_SpiritAttack(const CCreatureAction_SpiritAttack&); evidence: the vtable it stores at +0 (0x01275D74) has the RTTI .?AVCCreatureAction_SpiritAttack@@; the PDB name sets hold ??0CCreatureAction_SpiritAttack@@QAE@ABV0@@Z; its only caller 0x00855230 is the class's Clone (scalar new of the object, then this constructor); Ego_r.pdb CCreatureAction_SpiritAttack ends with PTarget (CIntelligentPointer<CThing>) and PParticleEmitter (CIntelligentPointer<CThing>), whose vtables 0x01238C6C / 0x01238C6C it stores after each pointer's base constructor; the base copy is CCreatureActionBase 0x0062EBC0.
// Label: the manifest's "CCreatureAction_BattleChargeImpact" is propagated across byte-identical bodies (family H017: seven creature-action copy
//   constructors with the same shape; retail has no identical-code folding, so each address is one class's constructor).
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) 0x0062EBC0, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::GetPItem() const 0x00A01B50, CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90;
//   vtables CCreatureAction_SpiritAttack 0x01275D74, CIntelligentPointer<CThing> 0x01238C6C, CIntelligentPointer<CThing> 0x01238C6C.
// Layout: retail CCreatureActionBase is 0xA8 bytes (12-byte containers), so PTarget sits at +0xA8 and PParticleEmitter at +0xB0
//   (Ego_r.pdb member names and types).
// Shape: the compiler's member-wise copy (the landed CCombatActionBase copy constructor 0x0062F3B0 pattern): each
//   CIntelligentPointer<T> copy is its base constructor, the template's vtable store and SetPItem(other.GetPItem()).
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
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_TYPED
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CTOR
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CONSTRUCTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SpiritAttack.h"
CCreatureAction_SpiritAttack::CCreatureAction_SpiritAttack(const CCreatureAction_SpiritAttack& other)
    : CCreatureActionBase(other)
    , PTarget(other.PTarget)
    , PParticleEmitter(other.PParticleEmitter)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_SpiritAttack& action) { action.CCreatureAction_SpiritAttack::~CCreatureAction_SpiritAttack(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
