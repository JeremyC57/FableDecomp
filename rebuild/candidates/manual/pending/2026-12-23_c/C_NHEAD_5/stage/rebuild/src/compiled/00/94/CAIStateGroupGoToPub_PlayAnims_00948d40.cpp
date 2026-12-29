// CAIStateGroup_GoToPub::PlayAnims(const CCharString&, const CCharString&, const CCharString&, long) -- play the into animation, then the loop animation up to loopCount times and the out-of animation, stopping early (true) once the table's tavern game is being played
// Leaf: ?PlayAnims@CAIStateGroup_GoToPub@@IAE_NABVCCharString@@00J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00948D40, length 428 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PTable +0x24), CVectorMap::LowerBound @ 0x0040F020 (GetTC expanded, TCI_TAVERN_GAME),
// the CCreatureAction_PlayAnimation constructor @ 0x008424F0, AIAction_PerformActionAndWait @ 0x0097DB70, AIAction_PerformAction @ 0x0097D8B0
// (the out-of animation), ~CCreatureActionBase @ 0x00693EF0 (the derived destructor is the compiler's).
// Name: protected member (IAE) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Shape: `game` is set to zero before GetTC; `failed` in bl and the final `sete al` come from `if (failed) return false; return true;`
// (`return !failed` adds an int-width `xor eax,eax`).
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

bool CAIStateGroup_GoToPub::PlayAnims(const CCharString& intoAnim, const CCharString& loopAnim, const CCharString& outAnim, long loopCount)
{
    CTCTavernGame* game = 0;
    PTable.Get()->GetTC(TCI_TAVERN_GAME, &game);
    bool failed = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), intoAnim, CSoundPair(),
                                                                              false, true, false, 0, 0), false) != AI_ACTION_FINISHED;
    if (failed)
        return false;
    while (loopCount > 0) {
        --loopCount;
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
