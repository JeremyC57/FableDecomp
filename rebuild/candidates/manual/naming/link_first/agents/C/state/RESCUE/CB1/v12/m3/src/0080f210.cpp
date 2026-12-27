// CTCNymph::CheckIfCanAttack(long) -- the nymph can attack when it has flown around long enough since the frame
// Leaf: ?CheckIfCanAttack@CTCNymph@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080F210, 39 bytes, thiscall, `ret 4`. Callee: CWorld::GetFrame 0x0049D870. Global: CMainGameComponent::ConstantFPS 0x01375550.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCNYMPH_FLOATAROUND
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CTCNYMPH_LIFETIME
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCNymph.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

void CTCNymph::CheckIfCanAttack(long frame)
{
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    long time = (CWorld::GetFrame() - frame) * framesPerSecond;
    if (time > PDef->FlyAroundTime)
        CanAttack = true;
}
