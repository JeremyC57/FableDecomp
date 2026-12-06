// Behaviour test for 0x006F5700 CCombatAction_GenericStrikeResponseBase::IsUsingAnimationMovement (links the REAL row object, NF264): a
// qualified (non-virtual) call on raw storage through a derived probe (the member is protected); the base callee is a counting test double.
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
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISUSINGANIMATIONMOVEMENT
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
#include <stddef.h>
#include <stdio.h>
static int g_calls = 0;
bool CCombatActionBase::IsUsingAnimationMovement() const { ++g_calls; return true; }
struct Probe : public CCombatAction_GenericStrikeResponseBase {
    static bool Call(const CCombatAction_GenericStrikeResponseBase* a)
    { return ((const Probe*)a)->CCombatAction_GenericStrikeResponseBase::IsUsingAnimationMovement(); }
    static size_t Off() { return offsetof(Probe, MoveOnHitOverride); }
};
int main()
{
    unsigned long storage[0x148 / 4] = { 0 };
    unsigned char* raw = (unsigned char*)storage;
    const CCombatAction_GenericStrikeResponseBase* action = (const CCombatAction_GenericStrikeResponseBase*)storage;
    bool off = Probe::Call(action);
    raw[0x134] = 1;
    bool on = Probe::Call(action);
    if (Probe::Off() == 0x134 && !off && on && g_calls == 1) { printf("006f5700_TEST PASS\n"); return 0; }
    printf("006f5700_TEST FAIL\n");
    return 1;
}
