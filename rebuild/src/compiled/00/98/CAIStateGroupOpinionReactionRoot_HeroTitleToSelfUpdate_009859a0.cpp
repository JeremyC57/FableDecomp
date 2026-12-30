// CAIStateGroup_OpinionReactionRoot::HeroTitleToSelfUpdate() -- say the hero title's "comment to self" line to the thing being reacted to; true when the speech action completed
// Leaf: ?HeroTitleToSelfUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009859A0, length 186 bytes, plain `ret`.
// PDB (Ego_r, donor 0x009A5C90): ?HeroTitleToSelfUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ. Only reference is the
// opinion-reaction table initializer @ 0x01222D8C (record 0x013BBE00, "OPINION_REACTION_TYPE_HEROTITLE_TO_SELF",
// runnable test 0x00985890 = HeroTitleToSelfIsRunnable).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (ThingReactingTo, packed +0x6B, twice), CVectorMap::LowerBound
// const @ 0x004365B0 (inlined GetInterface, type 0x29 = CTCHero), CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem
// @ 0x00A01B90 (the two by-value pointer arguments built in their slots: CIntelligentPointer<const CThing> vtable
// 0x01237F1C, CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8), CAIStateGroupBase::
// AIAction_SpeakAISpeechToTarget six-argument @ 0x009812C0.
// Shape: the bitset::test form of GetInterface (its bool materialised to a frame byte, result unused; the miss arm
// reads the never-written out pointer, which shares the lookup key's word); CTCHero::PHeroTitleSubDef (+0x18) is
// read through PeekHeroTitleSubDef(), its tag (+0x38 HeroTitleCommentToSelfTag) at the push. Result `== 2` (EAIActionReturn completed).
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CHEROTITLEDEF_COMMENTTAGS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_HEROTITLEUPDATES
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EAIAction.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CDefPointer.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CTCHero.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

bool CAIStateGroup_OpinionReactionRoot::HeroTitleToSelfUpdate()
{
    const CTCHero* hero;
    ThingReactingTo->PeekTC(TCI_HERO, &hero);
    return AIAction_SpeakAISpeechToTarget(ACTION_REPEAT_UNTIL_FINISHED, &GetCreature(), ThingReactingTo.Get(),
        hero->PeekHeroTitleSubDef().HeroTitleCommentToSelfTag, true, 0x93) == AI_ACTION_FINISHED;
}
