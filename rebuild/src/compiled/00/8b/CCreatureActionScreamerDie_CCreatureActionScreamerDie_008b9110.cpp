// Leaf: ??0CCreatureAction_ScreamerDie@@QAE@XZ
// CCreatureAction_ScreamerDie::CCreatureAction_ScreamerDie() -- base CCombatActionBase(250), own vtable (0x0127B374), the CIntelligentPointer at +0x114 default-constructed (base CBaseIntelligentPointer, its vtable 0x01238C6C, SetPItem(0))
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B9110, length 53 bytes.
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: no arguments (`ret`); the family-44 intelligent-pointer default constructor is inlined after this class's vtable store.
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
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERDIE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScreamerDie.h"
CCreatureAction_ScreamerDie::CCreatureAction_ScreamerDie()
    : CCombatActionBase(250)
    , PDieEffect(0)
{
}
