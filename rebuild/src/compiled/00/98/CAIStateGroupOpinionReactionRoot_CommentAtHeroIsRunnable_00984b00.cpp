// CAIStateGroup_OpinionReactionRoot::CommentAtHeroIsRunnable() -- the comment-at-hero reaction runs while the thing reacted to is set, alive,
//   and has the hero opinion deed log component
// Leaf: ?CommentAtHeroIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00984B00, 55 bytes: three GetPItem 0x00A01B50 calls on ThingReactingTo (+0x6B), the +0x91 bit 0 test
//   (IsDead) and the +0x28 bit 0x20000 test (HasTC(TCI_HERO_OPINION_DEED_LOG): component bitset word 2, bit 17 = interface 81).
// Identity: Ego_r.pdb + FableWin.pdb ?CommentAtHeroIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address
//   is in the Behaviours table (row 0x01221D20). The same three tests open the landed sibling 0x009863E0 CommentAboutHeroIsRunnable.
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, add-only opt-in _BEHAVIOURHANDLERS, agent BEH2).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_BEHAVIOURHANDLERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::CommentAtHeroIsRunnable()
{
    if (ThingReactingTo.Get() != 0 &&
        !ThingReactingTo.Get()->IsDead() &&
        ThingReactingTo.Get()->HasTC(TCI_HERO_OPINION_DEED_LOG))
        return true;
    return false;
}