// CAIStateGroup_OpinionReactionRoot::WifeGiftWantedIsRunnable() -- runnable when the creature is a wife who wants a nice gift
// Leaf: ?WifeGiftWantedIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00986140, 78 bytes: PBrain->PCreature, the TCI_WIFE presence bit (+0x38 & 0x800000, interface 215) and
//   LowerBound 0x0040F020 (key 0xD7) of CThing::GetTC; then CTCWife::WantsNiceGift 0x006CEEF0 -> `mov al,1`, else `xor al,al`.
// Identity: Ego_r.pdb (0x009A75D0) + FableWin.pdb ?WifeGiftWantedIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (the preamble of the landed sibling 0x00986060 WifeJustMarriedIsRunnable) and engine/CTCWife.h
//   with the add-only opt-in FABLE_RETAIL_CTCWIFE_NOTICEQUERIES (agent BEH6, run wife), which declares ?WantsNiceGift@CTCWife@@QAE_NXZ (Ego_r +
//   FableWin): BEST AFTER run wife (the landed 0x006CEEF0 defines that spelling only once the run lands).
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_NOTICEQUERIES
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_HEROIMITATION
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_REACTIONHANDLERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NSpeechGainManager.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/CTCWife.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::WifeGiftWantedIsRunnable()
{
    CTCWife* ptc_wife;
    if (GetCreature().GetTC(TCI_WIFE, &ptc_wife) && ptc_wife->WantsNiceGift())
        return true;
    return false;
}