// CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge(CThingCreatureBase&, long) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), Override and IsZTargetting cleared, own vtable (0x0128439C), Level from the argument
// Leaf: ??0CCreatureAction_CastBattleCharge@@QAE@AAVCThingCreatureBase@@J@Z
// NF123 (2026-11-20, q5016 + q6404): in-place respell of this row's own models: the constructor takes the creature by reference (Ego_r.pdb
//   0x009057C0 + FableWin.pdb 0x029F9970 ??0CCreatureAction_CastBattleCharge@@QAE@AAVCThingCreatureBase@@J@Z; the landed caller 0x0072C9C0
//   binds it), and so does the base constructor 0x00858030. Was PAV / PAV.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CE2F0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030
// Shape: init-list members in declaration order (Override, Level, IsZTargetting): the two byte stores from the zeroed
// ebx (which also built the sound pair) sink the vtable store below them, the Level store (argument slot) follows it.
// `ret 8`: two arguments.
// The retail layout is byte-packed (bool members followed by unaligned dwords/vectors: +0x115, +0x125...), as the
// PDB-derived engine headers also declare (#pragma pack(push, 1)); the pragma here reproduces that real layout.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_CTOR
#define FABLE_RETAIL_VT_CCREATUREACTION_CASTBATTLECHARGE
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastBattleCharge.h"
CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge(CThingCreatureBase& owner, long level)
    : CCombatActionBase(owner, 150, CSoundPair())
    , Override(false)
    , Level(level)
    , IsZTargetting(false)
{
}
