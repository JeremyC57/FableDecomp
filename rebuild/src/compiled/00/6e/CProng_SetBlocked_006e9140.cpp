// CProng::SetBlocked(bool blocked) -- mark the prong blocked: start a three-second blockage timer and release the occupier unless it is dead; unblocking clears the timer
// Leaf: ?SetBlocked@CProng@CDefendingCombatantInfo@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E9140, length 141 bytes.
// Callees: _ftol @ 0x00BFEA70, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, GetPItem @ 0x00A01B50,
// SetPItem @ 0x00A01B90, ~CBaseIntelligentPointer @ 0x00A01C10; the frame rate @ 0x01375550 and 3.0f @ 0x0122DED4.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_SETTERS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/ThingAlive.h"
#include "engine/CDefendingCombatantInfo.h"
#include "engine/CMainGameComponent.h"

void CDefendingCombatantInfo::CProng::SetBlocked(bool blocked)
{
    Blocked = blocked;
    if (blocked) {
        ProngBlockageTimer = (long)(CMainGameComponent::GetConstantFPS() * 3.0f);
        if (IS_THING_ALIVE(POccupier))
            POccupier = 0;
    } else {
        ProngBlockageTimer = 0;
    }
}
