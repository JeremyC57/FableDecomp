// CAIStateGroupBehaviourBase::UpdateEmote() -- after the current speech plus a random wait, re-arm the emote timer and sometimes play ST_EMOTE
// Leaf: ?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00957A20, length 339 bytes. Called by the landed 0x0096F050, which binds this spelling.
// Port + self respell (agent BEH29, 2026-12-06, the uWF ruling's queued port): was a row-local model (a made-up helper struct
//   CAIStateGroupBehaviourBaseMethods deriving the row-local CAIStateGroupBase and the generated CAIStateGroupBehaviourBase, with local CTCTalk /
//   CSoundPair / CCreatureActionBase / CCreatureAction_PlayAnimation / CAIBrain / CWorld models), self ?UpdateEmote@CAIStateGroupBehaviourBaseMethods@@QAE_NXZ
//   (made up). Now Ego_r.pdb 0x0097C610 + FableWin.pdb 0x02C03F10 ?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ (protected; engine/CAIStateGroupBehaviourBase.h
//   FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEEMOTE, add-only) on the shared headers, the recipe of the landed twin 0x0096F570
//   CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::UpdateLeaf (BEH28 uWF): CAIStateGroupBase::GetWorld 0x008FCFC0 and CWorld::GetFrame 0x0049D870,
//   CMainGameComponent::ConvertWFToSeconds 0x00415FD3, CThing::GetTC<CTCTalk> (inlined: bit 15 of +0x20, CVectorMap::LowerBound 0x0040F020),
//   CTCTalk::GetCurrentSpeechDuration 0x006E2840, GFRandom(100, GetPWorldSeed()) (GFROR13 0x00497890; the unsigned conversion), GFFloatRandom
//   0x004978A0, CCharString(const char*, long) 0x0099EBF0 ("ST_EMOTE"), the CCreatureAction_PlayAnimation ctor 0x008424F0, AIAction_PerformActionAndWait
//   0x0097DB70, ~CCreatureActionBase 0x00693EF0, ~CCharString 0x0099EAE0. Always returns true.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEEMOTE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCTalk.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroupBehaviourBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatRandom.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"

bool CAIStateGroupBehaviourBase::UpdateEmote()
{
    float now = CMainGameComponent::ConvertWFToSeconds((float)GetWorld().GetFrame());
    if (now - TriggerTime > RandomWaitTime + ThisSpeechDuration) {
        CTCTalk* talk;
        GetCreature().GetTC(&talk);
        ThisSpeechDuration = talk->GetCurrentSpeechDuration();
        TriggerTime = now;
        RandomWaitTime = (float)GFRandom(100, GetPWorldSeed()) * 0.03f + 2.0f;
        if (GFFloatRandom(1.0f, GetPWorldSeed()) < 0.25f) {
            CCharString name("ST_EMOTE");
            AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), name, CSoundPair(), false, true, false, 0, 0), false);
        }
    }
    return true;
}
