// CCombatWheel::ResetRings() -- reset every ring of the wheel
// Leaf: ?ResetRings@CCombatWheel@CDefendingCombatantInfo@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8BD0, length 36 bytes. No direct call and no stored address in Fable.exe.
// Callees: CCombatRing::Reset @ 0x006E8B60 on each 28-byte ring.
// Shape: the vector's end pointer is read again after every call; the `jmp` into the aligned loop head is VC7.1's loop layout.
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
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
#define FABLE_RETAIL_CCOMBATWHEEL_RESETRINGS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefendingCombatantInfo.h"

void CDefendingCombatantInfo::CCombatWheel::ResetRings()
{
    for (std::vector<CCombatRing>::iterator ring = CombatRings.begin(); ring != CombatRings.end(); ++ring)
        ring->Reset();
}
