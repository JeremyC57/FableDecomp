// CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell() -- CCreatureActionBase(150) through the inlined spell-action base, Level and DrainDefIndex zero, then this class's vtable
// Leaf: ??0CCreatureAction_CastWillDrainLifeSpell@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BBB10, length 48 bytes.
// Callees: 0x00857E40 CCreatureActionBase::CCreatureActionBase(long)
// The manifest label (C3DMeshFileXAnimatedPrimitiveChunk) is propagated; the vtable stored is
// CCreatureAction_CastWillDrainLifeSpell's (0x012645EC). The two zero stores at +0x114/+0x118 (PDB: Level,
// DrainDefIndex) precede the vtable store, so they belong to an inlined intermediate base constructor whose
// own vtable store is dropped (`__declspec(novtable)`: the retail spell-action base is abstract).
//
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLDRAINLIFESPELL_INLINE_CTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
namespace {
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CCreatureAction_CastWillDrainLifeSpell(); }   // the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
