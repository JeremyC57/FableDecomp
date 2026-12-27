// Leaf: ??0CCreatureAction_BriarRoseConcentrateInto@@QAE@AAVCThingCreatureBase@@0_N@Z
// CCreatureAction_BriarRoseConcentrateInto::CCreatureAction_BriarRoseConcentrateInto(CThingCreatureBase&, CThingCreatureBase&, bool) -- base CCombatActionBase(owner, 50, zeroed CSoundPair), own vtable (0x01287904), Imposter from the argument, PTarget built on the target
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E8BB0, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (the inline
// CIntelligentPointer(item) constructor: base, its vtable 0x01238C6C, SetPItem)
// Shape: init-list members in declaration order: the Imposter byte (third argument's slot +0x1c, `mov dl`) is stored
// between the vtable store and the member's constructor call, the target (second argument, +0x18) is pushed for SetPItem;
// the member address rides in edi. `ret 0Ch`: three arguments.
// The retail layout is byte-packed (bool members followed by unaligned dwords/vectors: +0x115, +0x125...), as the
// PDB-derived engine headers also declare (#pragma pack(push, 1)); the pragma here reproduces that real layout.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSECONCENTRATEINTO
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
#define FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO
#define FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO_CONSTRUCTORS
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BriarRoseConcentrateInto.h"
CCreatureAction_BriarRoseConcentrateInto::CCreatureAction_BriarRoseConcentrateInto(CThingCreatureBase& owner, CThingCreatureBase& enemy, bool imposter)
    : CCombatActionBase(owner, 50, CSoundPair())
    , Imposter(imposter)
    , PEnemy(&enemy)
{
}
