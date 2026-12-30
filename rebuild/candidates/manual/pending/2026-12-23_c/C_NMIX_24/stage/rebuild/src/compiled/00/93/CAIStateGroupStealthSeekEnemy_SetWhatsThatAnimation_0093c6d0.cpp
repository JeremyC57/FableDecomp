// CAIStateGroup_StealthSeekEnemy::SetWhatsThatAnimation(const CTCPerceiveThing* perceive) -- plays a random WHATS_THAT animation; the group ends unless the animation came to its end, the seek can go on and the enemy still stands where he was seen
// Leaf: ?SetWhatsThatAnimation@CAIStateGroup_StealthSeekEnemy@@AAEXPBVCTCPerceiveThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093C6D0, 215 bytes, `ret 4`.
// Name: private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CCharString's constructor 0x0099EBF0 / destructor 0x0099EAE0, CThingCreatureBase::GetRandomAnimFromName 0x00662D80, the constructor of CCreatureAction_PlayAnimation 0x00842570, CAIStateGroupBase::AIAction_PerformAction 0x0097D8B0,
//   ~CCreatureActionBase 0x00693EF0, IsStillRunnable 0x0093C4E0, CAIStateGroupBase::Terminate 0x008FCF40. Data: DELTA_NOTIONAL_ZERO 0x0129BA3C (read twice).
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_SEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroup_StealthSeekEnemy.h"
extern const float DELTA_NOTIONAL_ZERO;                               // 0x0129BA3C (1e-4f)

void CAIStateGroup_StealthSeekEnemy::SetWhatsThatAnimation(const CTCPerceiveThing* perceive)
{
    const CAnimationEntry& animation = GetCreature().GetRandomAnimFromName("WHATS_THAT", -1);
    EAIActionReturn result = AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair(), false, true, false, 0, 0));
    if (result == AI_ACTION_FINISHED && IsStillRunnable(*perceive)) {
        C3DVector diff = perceive->GetAwarenessPosition() - DetectedPos;
        if (!(diff.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO))
            return;
    }
    Terminate();
}
