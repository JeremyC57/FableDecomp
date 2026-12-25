// Leaf: ??0CCreatureAction_CastWillDrainLifeSpell@@QAE@AAVCThingCreatureBase@@PAV1@JJ@Z
// CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell(CThingCreatureBase&, CThingCreatureBase*, long, long) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), Level and DrainDefIndex from the arguments, own vtable, then the target stored into the inherited PTarget
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BBBA0, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (on PTarget at +0xa8).
// Shape: the three trailing arguments are loaded into registers together after the base call (target pushed for
// SetPItem, the two longs stored after the vtable). Vtable 0x012645EC (rtti-vtables.tsv); member names from the
// Ego_r.pdb layout (PDB +0x12c/+0x130; retail CCombatActionBase is 0x114 bytes, CCreatureActionBase 0xa8). `ret 10h`.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the name is the one of the three PDBs.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell(CThingCreatureBase& owner, CThingCreatureBase* target, long level, long drainDefIndex)
    : CCombatActionBase(owner, 150, CSoundPair())
    , Level(level)
    , DrainDefIndex(drainDefIndex)
{
    PTarget.SetPItem((CBaseObject*)target);
}
