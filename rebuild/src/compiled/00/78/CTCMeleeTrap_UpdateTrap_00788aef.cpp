// Leaf: ?UpdateStrikeAction@CTCMeleeTrap@@AAEXXZ
// Flags: /O1
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_VSLOTS3
#define FABLE_RETAIL_MELEE_STRIKE_DAMAGE_PASS31
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#include "engine/ETCInterfaceType.h"
#include "engine/CTCMeleeTrap.h"

void CTCMeleeTrap::UpdateStrikeAction()
{
    PerformPossibleTrapDamage(0.25f, GetTrapDef().TrapDamage);
}
