// Behaviour test for 0x00856190 CCombatActionBase::IsActionReadyForInterruptionByMovement (links the REAL row object, NF264; the HEAD test was a standalone copy of the
// free stand-in). A qualified (non-virtual) call on raw storage through a derived probe (the member is public).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include <stdio.h>
struct Probe : public CCombatActionBase {
    static bool Call(const CCombatActionBase* a) { C3DVector v; return ((const Probe*)a)->CCombatActionBase::IsActionReadyForInterruptionByMovement(v); }
};
int main()
{
    unsigned long storage[0x114 / 4] = { 0 };
    const CCombatActionBase* action = (const CCombatActionBase*)storage;
    bool r = Probe::Call(action);
    storage[0x74 / 4] = 0xffffffff;
    bool r2 = Probe::Call(action);
    if (r == false && r2 == false) { printf("AUTO_TINY_00856190_TEST PASS\n"); return 0; }
    printf("FAIL_00856190\n");
    return 1;
}
