exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOMES_1/mk2.py').read().split("W('005e1740'")[0])
W('009000bc',head('009000bc')+"""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WANDERAROUNDSHOPS
#include "engine/CAIStateGroup_WanderAroundShops.h"

CAIStateGroup_WanderAroundShops::CAIStateGroup_WanderAroundShops()
{
}
""")
W('00903216',head('00903216')+"""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_SETUPARENA_PASS23
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_JACK_STAGE1_ONACTIVATE
#define FABLE_RETAIL_JACK_STAGE1_ISRUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_ALLOC_DECLS
class CThing; class CWorld; class CThingAICreature; class C3DVector; class CThingCreatureBase;
#include "engine/CAIStateGroup_JackOfBladesStage1.h"

CAIStateGroup_JackOfBladesStage1::CAIStateGroup_JackOfBladesStage1()
{
}
""")
W('00843a80',head('00843a80')+"""#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
"""+D+"""#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayAnimation.h"

CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& owner, const CCharString& animName,
        float transitionInTime, const CSoundPair& sounds, bool useAnimationMovement, bool usePhysics,
        bool animMayNeedCameraPositionUpdatedInSpeakAndWait, long interruptionGroupID, long interruptionPriority)
    : CCreatureActionBase(owner, -1.0f, 1.0f,
          CAnimationEntry(GetRandomAnimFromName(owner, animName), (long)(transitionInTime * 15.0f)), sounds,
          interruptionGroupID, interruptionPriority)
    , UseAnimationMovement(useAnimationMovement)
    , UsePhysics(usePhysics)
    , StayOnLastFrame(false)
    , Looping(false)
    , NumberOfTimesToLoop(0)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(animMayNeedCameraPositionUpdatedInSpeakAndWait)
{
}
""")
