// CAIStateGroup_GoToPub::PlayAnims(const CCharString&, const CCharString&, const CCharString&, float) -- play the into animation, repeat the loop animation for the given number of seconds and play the out-of animation, stopping early (true) once the table's tavern game is being played
// Leaf: ?PlayAnims@CAIStateGroup_GoToPub@@IAE_NABVCCharString@@00M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00948EF0, length 480 bytes (+ int3 padding).
// Callees: as 0x00948D40, and CWorld::GetFrame @ 0x0049D870. Data: CMainGameComponent::ConstantFPS @ 0x01375550.
// Name: protected member (IAE) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Shape: as 0x00948D40; the frames per second are copied into a named long before the frame call. The loop test is retail's
// `frame > endFrame` (fild frame; fcomp end; test ah,41h; jne exit): the loop animation only repeats while the current frame is already PAST
// the end frame, so for a positive duration it never plays (retail behaviour, kept).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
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
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PLAYANIMS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_GOTOPUB_DRINK_PASS27
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingObject.h"
#include "engine/CTCTavernGame.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CAIBrain.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

bool CAIStateGroup_GoToPub::PlayAnims(const CCharString& intoAnim, const CCharString& loopAnim, const CCharString& outAnim, float seconds)
{
    CTCTavernGame* game = 0;
    PTable.Get()->GetTC(TCI_TAVERN_GAME, &game);
    bool failed = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), intoAnim, CSoundPair(),
                                                                              false, true, false, 0, 0), false) != AI_ACTION_FINISHED;
    if (failed)
        return false;
    long fps = CMainGameComponent::GetConstantFPS();
    float endFrame = (float)CWorld::GetFrame() + fps * seconds;
    while ((float)CWorld::GetFrame() > endFrame) {
        if (game && game->IsGameBeingPlayed())
            return true;
        failed = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), loopAnim, CSoundPair(),
                                                                             false, true, false, 0, 0), false) != AI_ACTION_FINISHED;
        if (failed)
            return false;
    }
    if (game && game->IsGameBeingPlayed())
        return true;
    failed = AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), outAnim, CSoundPair(),
                                                                  false, true, false, 0, 0)) != AI_ACTION_FINISHED;
    if (failed)
        return false;
    return true;
}
