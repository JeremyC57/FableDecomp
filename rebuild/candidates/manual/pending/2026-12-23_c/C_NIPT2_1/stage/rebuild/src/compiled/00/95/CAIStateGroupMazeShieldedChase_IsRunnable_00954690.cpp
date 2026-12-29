// CAIStateGroup_MazeShieldedChase::IsRunnable() -- for a creature with a physical shield spell: take its live best enemy as the target thing and run
// Leaf: ?IsRunnable@CAIStateGroup_MazeShieldedChase@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00954690, length 170 bytes, virtual slot 11.
// Callees: CVectorMap::LowerBound const 0x004365B0 (the expanded PeekTC<CTCTargetingBase>; its result is not tested), CTCTargetingBase::GetPBestEnemyCreatureForAttack (slot 29, +0x74),
//   CBaseIntelligentPointer constructor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / destructor 0x00A01C10 (a temporary CIntelligentPointer<CThing>, table 0x01238C6C).
#define FABLE_RETAIL_CAISTATEGROUP_MAZESHIELDEDCHASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CAIStateGroup_MazeShieldedChase.h"

bool CAIStateGroup_MazeShieldedChase::IsRunnable()
{
    if (GetCreature().HasTC(TCI_PHYSICAL_SHIELD_SPELL)) {
        const CTCTargetingBase* targeting;
        GetCreature().PeekTC(&targeting);
        CThing* enemy = targeting->GetPBestEnemyCreatureForAttack();
        if (enemy && !enemy->IsDead()) {
            PTargetThing = CIntelligentPointer<CThing>(enemy);
            return true;
        }
    }
    return false;
}
