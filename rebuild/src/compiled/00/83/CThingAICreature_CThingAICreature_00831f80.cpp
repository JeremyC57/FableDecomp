// CThingAICreature::CThingAICreature() -- construct the AI creature: creature base of thing type 1, null relationship/building/family pointers, empty brain name, debug list and suspender set, cleared speeds and flag bits
// Leaf: ??0CThingAICreature@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00831F80, 319 bytes (+1 int3), `ret`.
// Callees: CThingCreatureBase::CThingCreatureBase(unsigned long type) @ 0x00666090 (landed), CBaseIntelligentPointer ctor
//   @ 0x00A01B10 (x5), CCharString::CCharString() @ 0x0099E4B0, malloc @ 0x00BFEA0E (list header node 0x10, set header
//   node 0x14; one deferred `add esp,8`).
// Vtables: CThingAICreature 0x0127293C; CIntelligentPointer<CThingBuilding> 0x01244344 (x2); CIntelligentPointer
//   <CThingAICreature> 0x0123E7E0 (x3).
// Layout: retail CThingCreatureBase is 0x160 (the landed base ctor), so the PDB CThingAICreature members sit 0x28 low:
//   RelationshipsInit +0x160, HomeBuilding +0x168, WorkBuilding +0x170, Father/Mother/SpouseCreature +0x178/+0x180/+0x188,
//   OverridingBrainName +0x190, DebugRenderHandles +0x194 (4-byte STLport list), MoodSprite +0x198, MoodSpriteCounter
//   +0x19C, PCurrentBrainOutput +0x1A0, PBrain +0x1A8, WFTimeLastDamaged +0x1B0, VillageTaskPerforming +0x1B4, the four
//   speeds +0x1B8..+0x1C4, flag bits +0x1C8/+0x1C9, Suspenders +0x1CC (STLport set: header node pointer + count).
//   Classes: engine/CThingAICreature.h over engine/CThingCreatureBase.h (account C, 2026-12-26; before, a local model).
// Shape: init list in declaration order through one zero register (ebx); the list head is zeroed, then given its
//   self-linked header node; the set is the inlined _Rb_tree ctor (header zeroed, node malloc'd, count 0, red colour,
//   null parent, leftmost/rightmost re-read through the member); the flag bits are mem-initializers in declaration order
//   (the landed CThing ctor 0x004C9030 idiom), so they are set before the set's malloc: the first byte folds to one store,
//   the second to `and 0E4h ; or 4` with its load hoisted above the speed stores (body assignments land after the set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_CTOR
#define FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#define FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION
#define FABLE_RETAIL_CTHINGAICREATURE_OVERRIDES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingAICreature   // its deleting destructor 0x004D6931 is size code
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"
#include "engine/CThingAICreature.h"

CThingAICreature::CThingAICreature()
    : CThingCreatureBase(1)
    , MoodSprite(0)
    , MoodSpriteCounter(0)
    , WFTimeLastDamaged(0)
    , VillageTaskPerforming(0)
    , MaxWalkingSpeed(0)
    , MaxJoggingSpeed(0)
    , MaxRunningSpeed(0)
    , MaxFlyingSpeed(0)
    , PerformingVillageTaskFlag(false)
    , AISuspended(false)
    , HasInformation(false)
    , WanderWithInformation(false)
    , WaveWithInformation(false)
    , ContinueAIWithInformation(false)
    , ImmuneToAttack(false)
    , EnableCreatureAutoPlacing(false)
    , AllowedToFollowHero(false)
    , RegionFollowingOverriddenFromScript(false)
    , RespondingToFollowAndWait(true)
    , CanBeCourted(false)
    , CanBeMarried(false)
{
}