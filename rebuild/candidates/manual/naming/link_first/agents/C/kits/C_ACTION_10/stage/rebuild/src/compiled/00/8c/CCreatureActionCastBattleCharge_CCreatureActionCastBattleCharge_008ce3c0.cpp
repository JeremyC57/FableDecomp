// Leaf: ??0CCreatureAction_CastBattleCharge@@QAE@XZ
// CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge() -- default constructor: base CCombatActionBase(0), own vtable (0x0128439C), Override, Level and IsZTargetting cleared
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CE3C0, length 48 bytes.
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40
// Shape: immediate zero stores in declaration order after the vtable store (no register was zeroed for anything
// else, so each store carries its own immediate).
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
CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge()
    : CCombatActionBase(0)
    , Override(false)
    , Level(0)
    , IsZTargetting(false)
{
}
