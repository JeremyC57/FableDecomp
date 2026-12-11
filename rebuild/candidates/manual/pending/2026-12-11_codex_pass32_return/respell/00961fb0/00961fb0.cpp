// Leaf: ?IsRunnable@CAIStateGroup_IceTrollIcicleAssault@@MAE_NXZ
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT
#define FABLE_RETAIL_CTCBOSS_ISREADYFORPHASECHANGE
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCREATUREACTION_TELEPORT
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CWorld.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TeleportOut.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CVectorFilter_FurtherFromPointThan.h"
#include "engine/NCreatureHiding.h"
#include "engine/GFRandom.h"
#include "stlport/position_algorithms.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCBoss.h"
#include "engine/CMainGameComponent.h"

#include "engine/ThingAlive.h"
#include "engine/GFSqr.h"
#include "engine/CSnowTrollDef.h"
#include "engine/CAIStateGroup_IceTrollIcicleAssault.h"

bool CAIStateGroup_IceTrollIcicleAssault::IsRunnable()
{
    CTCTargetingBase* ptc_targeting = 0;
    if (GetCreature().GetTC(&ptc_targeting)) {
        CThing* ptarget=ptc_targeting->GetPBestEnemyCreatureForAttack();
        if (IS_THING_ALIVE(ptarget)) {
            const CTCBoss* ptc_boss;
            if (GetCreature().GetTC(&ptc_boss) && ptc_boss->IsReadyForPhaseChange()) {
                PTarget=ptarget;
                return true;
            }
            CDefPointer<const CSnowTrollDef> pdef(NULL_DEF);
            if (GetCreature().GetPBaseDef()->GetSubDef(&pdef) && pdef->IceTrailDistanceLimit>0.0f) {
                if ((ptarget->GetPos()-GetCreature().GetPos()).GetSquaredMagnitude2D()>GFSqr(pdef->IceTrailDistanceLimit)) {
                    PTarget=ptarget;
                    return true;
                }
            }
        }
    }
    return false;
}
