// CCreatureAction_GeneralInterruptedAttack::CCreatureAction_GeneralInterruptedAttack(CThingCreatureBase&, CThing&, CCharString) -- base CCombatActionBase(owner, target, 200, zeroed CSoundPair), own vtable, the by-value name handed to the base setter, then its destructor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087CF90, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30,
// CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated manifest label), CCharString::~CCharString @ 0x0099EAE0.
// Shape: the third argument is a CCharString BY VALUE -- its address is taken in the argument area (`lea eax,[esp+18h]`)
// for the setter and the destructor runs on that slot before the return (a reference would be pushed from the slot
// instead). The class adds no data (vtable 0x01277A14). `ret 0Ch`: three argument slots.
// Port (agent BEH36 uOB, 2026-12-07): the row-local CCharString / CSoundPair / CCombatActionBase / class models replaced by the shared
// headers (the 0x0087E710 Clone preamble: FABLE_RETAIL_KRAKEN_ROAR selects CCombatActionBase.h's first, full-PDB branch, which declares the target ctor and
// SetCombatAnimation; the class's _VIRTUAL_MODEL)
// and the PDB reference parameters: self ??0CCreatureAction_GeneralInterruptedAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@VCCharString@@@Z
// (Ego_r 0x00840FC0 + FableWin 0x02873EA0; was the stand-in PAV / PAV form), declared by the new add-only opt-in
// FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_CTOR. Base ctor ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z
// (0x00857F30, both PDB sets), ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z (0x008574D0, both PDB sets).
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
#define FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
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
#include "engine/CCreatureAction_GeneralInterruptedAttack.h"

CCreatureAction_GeneralInterruptedAttack::CCreatureAction_GeneralInterruptedAttack(CThingCreatureBase& creature, CThing& target, CCharString anim_name)
    : CCombatActionBase(creature, target, 200, CSoundPair())
{
    SetCombatAnimation(anim_name);
}
// Leaf: ??0CCreatureAction_GeneralInterruptedAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@VCCharString@@@Z
