// CIsOpinionSourceWithReaction::CIsOpinionSourceWithReaction(CAIStateGroup_OpinionReactionRoot* group) -- opinion-reaction filter: remember the state group and the world's reaction manager, work out whether the creature follows the player (AI follower or region follower of the hero's thing), whether it is aware of the player for reactions (its opinion-of-hero target is the hero with a non-zero awareness and the flag set), and cache its opinion-of-hero component
// Leaf: ??0CIsOpinionSourceWithReaction@@QAE@PAVCAIStateGroup_OpinionReactionRoot@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095F9A0, length 416 bytes (`ret 4`).
// Callees: CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::PeekMyPlayer 0x0049D9D0, CPlayer::GetPControlledCreature 0x00487DC0,
//   CTCPerceiveThing::GetPerceivedThing 0x007446A0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const 0x004365B0 (inside GetTC / PeekTC),
//   CTCFollowed::IsFollower 0x006D4D70, CTCRegionFollower::IsRegionFollower 0x006AEB60. Data: CMainGameComponent::PMainGameComponent 0x013B86A0
//   (its PWorld +0x24, the world's POpinionReactionManager +0x74); 0.0f 0x0122DEDC.
// Layout: Ego_r.pdb CIsOpinionSourceWithReaction (0x14): PStateGroup +0, PTCOpinion +4, ReactionManager +8, IsFollowingPlayer +0xc,
//   IsAwareOfPlayerForReactions +0xd (PTCOpinion points to const in all three PDBs). Interfaces: 0xBC CTCFollowed, 0x7A CTCRegionFollower, 0x34 CTCPerceiveThing (AwarenessTimer +0x18,
//   IgnoreFOVLineOfSight +0x2F), 0x4F CTCCreatureOpinionOfHero (PTCOpinion).
// Classes: all from the shared headers.
// Shape: each flag is ONE `&&`/`||` expression assigned to the member (retail's `mov eax,1 / xor eax,eax` then `mov [ebp+0xc],al`; if-statements or
//   inline bool helpers add a frame byte and `mov al,1`); the creature is re-read in each call argument; the hero is a named local (ebx) set by an if/else.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_OPINION_FILTER_PASS27
#define FABLE_RETAIL_CISOPINIONSOURCEWITHREACTION_CONST_OPINION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCOPINIONSOURCE_AWARENESS_PEEKS
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_THREATSOURCE
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DEEDREACTIONS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NCREATUREAI_AWARE_INDIRECTLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_THINGFLAGS
#define FABLE_RETAIL_CTCPERCEIVETHING_ALERTNEARBY_PASS24
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "engine/COpinionReactionBehaviour.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCOpinionSource.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CIsOpinionSourceWithReaction.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
#include "engine/CAIBrain.h"
#include "engine/COpinionReactionManager.h"
#include "engine/NCreatureAI.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CTCFollowed.h"
#include "engine/CTCRegionFollower.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // the copy of CTCPerceiveThing::IsAwareOfThing is size code in Fable.exe (0x00643B3B)
#endif
#include "engine/CTCPerceiveThing.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

CIsOpinionSourceWithReaction::CIsOpinionSourceWithReaction(CAIStateGroup_OpinionReactionRoot* group)
    : PStateGroup(group), PTCOpinion(0), ReactionManager(&CMainGameComponent::Get()->GetWorld().GetOpinionReactionManager())
{
    const CThing* hero;
    if (group->GetWorld().PeekMyPlayer())
        hero = group->GetWorld().PeekMyPlayer()->GetPControlledCreature();
    else
        hero = 0;
    const CTCFollowed* followed;
    const CTCRegionFollower* regionFollower;
    IsFollowingPlayer = hero
        && ((hero->PeekTC(&followed) && followed->IsFollower(&group->GetCreature()))
            || (hero->PeekTC(&regionFollower) && regionFollower->IsRegionFollower(&group->GetCreature())));
    const CTCPerceiveThing* perception;
    IsAwareOfPlayerForReactions = PStateGroup && PStateGroup->GetCreature().PeekTC(TCI_PERCEIVE_THING, &perception)
        && perception->GetPerceivedThing() == hero && perception->IsAwareOfThing() && perception->IsThingIgnoreFOVLineOfSight();
    if (PStateGroup)
        PStateGroup->GetCreature().PeekTC(TCI_CREATURE_OPINION_OF_HERO, &PTCOpinion);
}
