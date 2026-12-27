// CAIStateGroup_BriarRoseWillUse::IsRunnable() -- true when the next frame for a spell has come and the targeting component has a living enemy, which becomes PEnemy
// Leaf: ?IsRunnable@CAIStateGroup_BriarRoseWillUse@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00956CE0, 170 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Slot 11 of the class table 0x0128C3C8.
// Callees: CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870, CVectorMap::LowerBound const 0x004365B0,
//   CTCTargetingBase::GetPBestEnemyCreatureForAttack (slot 29).
// Class table in the object: CIntelligentPointer<CThing> 0x01238C6C, of the pointer value that an assignment makes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_OVERRIDES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CAIStateGroup_BriarRoseWillUse.h"

bool CAIStateGroup_BriarRoseWillUse::IsRunnable()
{
    if (GetWorld().GetFrame() >= NextWillUseFrame) {
        const CTCTargetingBase* targeting;
        if (GetCreature().PeekTC(TCI_TARGETING, &targeting)) {
            CThing* enemy = targeting->GetPBestEnemyCreatureForAttack();
            if (IS_THING_ALIVE(enemy)) {
                PEnemy = enemy;
                return true;
            }
        }
    }
    return false;
}
