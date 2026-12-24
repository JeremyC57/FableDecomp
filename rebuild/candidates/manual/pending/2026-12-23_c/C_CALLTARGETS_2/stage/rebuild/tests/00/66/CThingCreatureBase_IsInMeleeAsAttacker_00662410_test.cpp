// Test for 0x00662410 CThingCreatureBase::IsInMeleeAsAttacker: links the source object; PeekWorld (stubbed) hands back a world whose
// +0x4C combat manager records the creature it was asked about and answers; the answer comes back unchanged, and the other question is never asked.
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
static unsigned char g_manager[0x50];
static const void* g_asked;
static const void* g_askedManager;
static bool g_answer;
static int g_worldCalls, g_other;
bool CCombatManager::IsAttacker(const CThingCreatureBase& creature) const { g_asked = &creature; g_askedManager = this; return g_answer; }
bool CCombatManager::IsAttacked(const CThingCreatureBase&) const { ++g_other; return !g_answer; }
const CWorld& CThing::PeekWorld() const { ++g_worldCalls; return *(const CWorld*)g_world; }
int main()
{
    static unsigned char thing[0x200];
    *(void**)(g_world + 0x4C) = g_manager;
    const CThingCreatureBase& c = *(const CThingCreatureBase*)thing;
    g_answer = true;
    bool ok = c.IsInMeleeAsAttacker() == true && g_asked == &c && g_askedManager == g_manager;
    g_answer = false; g_asked = 0; g_askedManager = 0;
    ok = ok && c.IsInMeleeAsAttacker() == false && g_asked == &c && g_askedManager == g_manager && g_worldCalls == 2 && g_other == 0;
    if (!ok) { puts("00662410_TEST FAIL"); return 1; }
    puts("00662410_TEST PASS");
    return 0;
}
