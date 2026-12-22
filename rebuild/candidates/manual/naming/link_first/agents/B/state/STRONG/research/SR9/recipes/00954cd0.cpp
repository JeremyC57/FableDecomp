// Leaf: ?IsRunnable@CAIStateGroup_MazeTutorialBattleUseShield@@UAE_NXZ
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLEUSESHIELD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CWhisperBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBoss.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MazeTutorialBattleUseShield.h"

bool CAIStateGroup_MazeTutorialBattleUseShield::IsRunnable()
{
    CTCBoss* boss;
    GetCreature().GetTC(TCI_BOSS, &boss);
    if (boss->GetBossPhase() == 2) {
        const CTCTargetingBase* targeting;
        GetCreature().PeekTC(TCI_TARGETING, &targeting);
        CThing* target = targeting->GetPBestEnemyCreatureForAttack();
        if (IS_THING_ALIVE(target)) {
            float elapsed = (float)(GetWorld().GetFrame() - FrameOfLastShield);
            if (elapsed > CMainGameComponent::GetConstantFPS() * 8.0f) {
                FrameOfLastShield = GetWorld().GetFrame();
                CDefPointer<const CWhisperBattleDef> def;
                GetCreature().PeekBaseDef().GetSubDef(&def);
                PTargetThing = CIntelligentPointer<CThing>(target);
                return true;
            }
        }
    }
    return false;
}
