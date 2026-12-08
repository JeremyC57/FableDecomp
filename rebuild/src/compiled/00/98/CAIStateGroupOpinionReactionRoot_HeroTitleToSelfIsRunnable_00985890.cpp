// CAIStateGroup_OpinionReactionRoot::HeroTitleToSelfIsRunnable() -- the hero-title "comment to self" reaction can run when the thing reacted to is a hero with a
//   title whose HeroTitleCommentToSelfTag is set, more than 3 units away, and (for a player-controlled thing) the creature's attitude to the player is not
//   disdain, offensive or fear
// Leaf: ?HeroTitleToSelfIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00985890, 262 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?HeroTitleToSelfIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall; the runnable test of the
//   Behaviours table row 0x01221D20; tier 1b: bound by landed callers).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (ThingReactingTo +0x6B, three times), CVectorMap::LowerBound const 0x004365B0
//   (inline PeekTC<const CTCHero>, interface 0x29), CThing::GetPos 0x004C73D0 (twice), CAIStateGroupBase::PeekWorld 0x008FCFA0,
//   COpinionReactionManager::GetThingAttitudeToPlayer 0x00701840. Float 3.0f 0x0122DED4.
// Inline: CTCHero::GetTitle (+0x10, Ego_r.pdb + FableWin.pdb ?GetTitle@CTCHero@@QBE?AW4EHeroTitle@@XZ) and PeekHeroTitleSubDef (+0x18);
//   CHeroTitleDef::HeroTitleCommentToSelfTag +0x38 (Ego_r.pdb; 0x009858E2); CClass::GetType (+0x10 == 2); CWorld::PeekOpinionReactionManager (+0x74).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO + _REACTIONHANDLERS, existing); engine/CTCHero.h
//   add-only nested opt-in FABLE_RETAIL_CTCHERO_GETTITLE (agent T1B2); engine/CHeroTitleDef.h nested opt-in
//   FABLE_RETAIL_CHEROTITLEDEF_COMMENTTAGS (requested: HEADER_REQUESTS.tsv, def lane header).
// Shape: the GetType()==2 arm is written first (retail jne to the shared mov al,1 tail); the attitude result is an int
//   (mov eax,1 / xor eax,eax) from the && chain. EHeroTitle's TITLE_NONE is the Ego_r.pdb enumerator (W4EHeroTitle@@ = 0).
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
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_REACTIONHANDLERS
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_CTCHERO_GETTITLE
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CHEROTITLEDEF_COMMENTTAGS
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTITUDETOPLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCOPINIONSOURCE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/EOpinion.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/CTCOpinionSource.h"
#include "engine/CWorld.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CHeroTitleDef.h"
enum EHeroTitle { TITLE_NONE = 0 };                     // Ego_r.pdb EHeroTitle (W4EHeroTitle@@): TITLE_NONE = 0 (the value the row tests)
#include "engine/CTCHero.h"

bool CAIStateGroup_OpinionReactionRoot::HeroTitleToSelfIsRunnable()
{
    const CTCHero* hero;
    if (ThingReactingTo->PeekTC(&hero) && hero->GetTitle() != TITLE_NONE &&
        hero->PeekHeroTitleSubDef().HeroTitleCommentToSelfTag > 0) {
        if ((ThingReactingTo->GetPos() - GetCreature().GetPos()).GetMagnitude() > 3.0f) {
            if (ThingReactingTo->GetType() == 2) {
                EOpinionAttitudeType attitude = PeekWorld().PeekOpinionReactionManager().GetThingAttitudeToPlayer(GetCreature());
                return attitude != OPINION_ATTITUDE_TYPE_DISDAIN && attitude != OPINION_ATTITUDE_TYPE_OFFENSIVE &&
                    attitude != OPINION_ATTITUDE_TYPE_FEAR;
            }
            return true;
        }
    }
    return false;
}