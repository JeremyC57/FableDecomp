// Behaviour test for CThingCreatureBase::GetCombatManager() const @ 0x00661EC0: links the row's object. CThing::PeekWorld (stubbed below) hands
// back a world whose combat manager pointer (+0x4C) is a sentinel; the reference returned must be that object, the world must be asked once, and
// for the creature itself.
#include <stdio.h>
#define FABLE_RETAIL_GROUP_ACTION_FACING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_ISATTACKER
#define FABLE_RETAIL_CCOMBATMANAGER_ISATTACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"

static unsigned char g_world[0x50];
static const void* g_asked;
static int g_calls;

// the other two functions of the unit call these; this test does not reach them
static int g_strangers;
bool CCombatManager::IsAttacker(const CThingCreatureBase&) const { ++g_strangers; return false; }
bool CCombatManager::IsAttacked(const CThingCreatureBase&) const { ++g_strangers; return false; }

const CWorld& CThing::PeekWorld() const
{
    ++g_calls;
    g_asked = this;
    return *(const CWorld*)g_world;
}

int main()
{
    static unsigned char thing[0x200];
    CCombatManager* sentinel = (CCombatManager*)0xDEADBEEF;
    *(CCombatManager**)(g_world + 0x4C) = sentinel;
    const CThingCreatureBase& creature = *(const CThingCreatureBase*)thing;
    const CCombatManager& got = creature.GetCombatManager();
    if (&got == sentinel && g_calls == 1 && g_strangers == 0 && g_asked == (const CThing*)&creature)
        printf("CTHINGCREATUREBASE_00661ec0_TEST PASS\n");
    else
        printf("CTHINGCREATUREBASE_00661ec0_TEST FAIL got=%p calls=%d\n", (const void*)&got, g_calls);
    return 0;
}
