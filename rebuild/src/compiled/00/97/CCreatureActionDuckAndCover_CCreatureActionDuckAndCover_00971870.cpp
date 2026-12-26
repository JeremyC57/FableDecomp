// CCreatureAction_DuckAndCover::CCreatureAction_DuckAndCover(const CCreatureAction_DuckAndCover&) -- copy constructor: base CCombatActionBase(other), own vtable, three dword members +0x114..+0x11c copied memberwise
// Leaf: ??0CCreatureAction_DuckAndCover@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00971870, length 63 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// The manifest label (CAbilityTrackLevelDef) is propagated: the vtable stored, 0x012974A4, is
// CCreatureAction_DuckAndCover in rtti-vtables.tsv. The base is 0x114 bytes here; the three
// members after it are copied one register each (a user copy constructor's memberwise shape).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_DUCKANDCOVER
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_DUCKANDCOVER_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DuckAndCover.h"
CCreatureAction_DuckAndCover::CCreatureAction_DuckAndCover(const CCreatureAction_DuckAndCover& other)
    : CCombatActionBase(other)
    , FacingDirection(other.FacingDirection)
{
}
