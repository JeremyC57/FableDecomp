// CAIStateGroup_OpinionReactionRoot::WifeJustMarriedIsRunnable() -- runnable when the creature is a wife who has just married and loves or likes the hero
// Leaf: ?WifeJustMarriedIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00986060, 89 bytes: PBrain->PCreature, the TCI_WIFE presence bit (+0x38 & 0x800000, interface 215)
//   and LowerBound 0x0040F020 (key 0xD7) of CThing::GetTC; JustMarried (+0x25) and OpinionAttitude (+0x10) 13 / 14 (WIFE_LOVE / WIFE_LIKE) -> `mov al,1`, else `xor al,al`.
// Identity: Ego_r.pdb + FableWin.pdb ?WifeJustMarriedIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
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
bool CAIStateGroup_OpinionReactionRoot::WifeJustMarriedIsRunnable()
{
    CTCWife* ptc_wife;
    if (GetCreature().GetTC(TCI_WIFE, &ptc_wife) && ptc_wife->JustMarried &&
        (ptc_wife->OpinionAttitude == OPINION_ATTITUDE_TYPE_WIFE_LOVE || ptc_wife->OpinionAttitude == OPINION_ATTITUDE_TYPE_WIFE_LIKE))
        return true;
    return false;
}