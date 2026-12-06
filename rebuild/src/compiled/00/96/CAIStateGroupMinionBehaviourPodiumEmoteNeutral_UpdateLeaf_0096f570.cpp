// CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::UpdateLeaf() -- once the current speech plus a random 2..5 s pause has elapsed, restamp the time, re-read the creature's speech duration, roll a new pause, and with a 10% chance play the ST_EMOTE animation
// Leaf: ?UpdateLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?UpdateLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@QAEXXZ; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128D16C slot 15 = 0x0096F570.
//   Declaration only (virtual / access / types as the PDB); the local model already has its vptr, so no member moves.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096F570, length 384 bytes (+ int3 padding).
// Callees: ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ @ 0x008FCFC0, ?GetFrame@CWorld@@SIJXZ @ 0x0049D870 (static, through the object),
//          ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z @ 0x00415FD3 (static __fastcall, float on the stack), CVectorMap::LowerBound
//          @ 0x0040F020 (GetTC<CTCTalk>, interface 0xf = bit 15 of +0x20: `test ch,ch ; jns`; the result is not checked, so the
//          absent path reads the unset out pointer), ?GetCurrentSpeechDuration@CTCTalk@@QBEMXZ @ 0x006E2840, ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ
//          @ 0x008FCFD0, GFROR13 @ 0x00497890, CCharString(const char*, long) @ 0x0099EBF0 ("ST_EMOTE" @ 0x01294E2C) / ~CCharString
//          @ 0x0099EAE0, CCreatureAction_PlayAnimation ctor @ 0x008424F0, AIAction_PerformActionAndWait @ 0x0097DB70, ~CCreatureActionBase @ 0x00693EF0.
// Globals: 4294967296.0f @ 0x0122DCB4 (unsigned fild fix-up), 0.03f @ 0x0126F1AC, 2.0f @ 0x0129707C, 0.01f @ 0x01230A5C,
//          0.1f @ 0x01297078.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the CThing* stand-in); the creature
//   goes by reference as the PDB declares (R489-3): GetCreature() is the header's CThingAICreature& (FableWin ?GetCreature@CAIStateGroupBase@@IBEAAVCThingAICreature@@XZ).
// Port (agent BEH28, 2026-12-06): the local CThing / CAIStateGroupBase / CAIBrain / CTCTalk / CWorld / CCreatureAction_PlayAnimation /
//   CSoundPair models replaced by the shared headers; the class is engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h (Ego_r members
//   ThisSpeechDuration +0x3C, RandomWaitTime +0x40, TriggerTime +0x44, in place of the descriptive SpeechDuration / Pause / LastEmoteTime);
//   0x00415FD3 is bound as ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z (was the made-up free ?DivideByGameSpeed@@YGMM@Z); the seed-form
//   random is the inline GFRandom(range, seed) of engine/GFRandom.h (Ego_r ?GFRandom@@YIKKPAK@Z, the ROR13 call out of line).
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
#define FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_R1_IMPLICIT_CTOR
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
#include "engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"

void CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::UpdateLeaf()
{
    float now = CMainGameComponent::ConvertWFToSeconds((float)GetWorld().GetFrame());
    if (now - TriggerTime > ThisSpeechDuration + RandomWaitTime) {
        CTCTalk* talk;
        GetCreature().GetTC(&talk);
        ThisSpeechDuration = talk->GetCurrentSpeechDuration();
        TriggerTime = now;
        RandomWaitTime = (float)GFRandom(100, GetPWorldSeed()) * 0.03f + 2.0f;
        if ((float)GFRandom(100, GetPWorldSeed()) * 0.01f < 0.1f) {
            CCharString name("ST_EMOTE");
            AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), name, CSoundPair(), false, true, false, 0, 0), false);
        }
    }
}
