// CAIStateGroup_OpinionReactionRoot::WifeGiftWantedUpdate() -- post the OPINION_DEED_TYPE_WIFE_GIFT_WANTED deed to the hero opinion deed log of the thing reacted to; always true
// Leaf: ?WifeGiftWantedUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00986190, 117 bytes: GetPItem 0x00A01B50 on ThingReactingTo (+0x6B), the TCI_HERO_OPINION_DEED_LOG
//   bit +0x28 & 0x20000 and LowerBound 0x0040F020 (key 0x51) of GetTC, a second GetPItem for GetPos 0x004C73D0 (the target's position),
//   CTCHeroOpinionDeedLog::PostDeed 0x006C6990 (deed 84, post type 1 RECIPIENT, creature PBrain->PCreature, the rest 0); `mov al,1`.
// Identity: Ego_r.pdb + FableWin.pdb ?WifeGiftWantedUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
//   (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, add-only opt-in _REACTIONHANDLERS, agent BEH3).
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCWIFE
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
bool CAIStateGroup_OpinionReactionRoot::WifeGiftWantedUpdate()
{
    CTCHeroOpinionDeedLog* ptc_deed_log;
    if (ThingReactingTo.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &ptc_deed_log))
        ptc_deed_log->PostDeed(OPINION_DEED_TYPE_WIFE_GIFT_WANTED, ThingReactingTo.Get()->GetPos(), 0, &GetCreature(),
            OPINION_POST_DEED_TYPE_RECIPIENT, false, false, 0, false, 0);
    return true;
}