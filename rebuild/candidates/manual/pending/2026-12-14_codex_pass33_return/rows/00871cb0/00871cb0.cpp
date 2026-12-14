// Leaf: ?GetTarget@CCombatActionBase@@QBEPBVCThing@@XZ
// Flags: /O2 /Oy /W3
// FableWin 02838020. The action-event renderer queries this tracked target.
#define FABLE_RETAIL_COMBAT_TARGET_PASS33
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCombatActionBase.h"
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"

const CThing* CCombatActionBase::GetTarget() const
{
    return PTarget.Get();
}
