// CAIStateGroup_OpinionReactionRoot::RespectfulGreetIsRunnable() -- runnable while the thing reacted to is within 4.0f of the creature
// Leaf: ?RespectfulGreetIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00984570, 95 bytes: PBrain->PCreature (+0x04, +0x18) loaded, GetPItem 0x00A01B50 on
//   ThingReactingTo (+0x6B), CThing::GetPos 0x004C73D0 on the creature then on the target, the target-minus-creature difference,
//   its x87 magnitude (fsqrt) compared < the float literal (4.0f), `mov al,1` / `xor al,al` (the if / return form).
// Identity: Ego_r.pdb + FableWin.pdb ?RespectfulGreetIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
//   (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, add-only opt-in _REACTIONHANDLERS, agent BEH3).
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
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::RespectfulGreetIsRunnable()
{
    if ((ThingReactingTo->GetPos() - GetCreature().GetPos()).GetMagnitude() < 4.0f)
        return true;
    return false;
}