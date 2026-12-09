// CAIStateGroup_MinionKidGroupTag::OnActivate() -- put the kid in creature mode 1 (remembering whether this
// Leaf: ?OnActivate@CAIStateGroup_MinionKidGroupTag@@UAEXXZ
// Naming (agentNF31, 2026-11-12): callee 0x008137B0 respelled SetTagger(CThing*) -> SetTagger(const CThingAICreature*) (Ego_r.pdb
//   0x00811460 + FableWin.pdb 0x026C3B20); the brain's creature (Ego_r CAIBrain::Creature, CThingAICreature, +0x18) is passed as is.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// state group added it), activate the kid in the tag group (CTCCreatureGroup::ActivateMember, slot 31) and make it the tagger when it started the game or
// nobody is "it".
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00934120, length 151 bytes (+ int3 padding). Vtable slot 2.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x31 = CTCCreatureModeManager, bit
// 17 of the bitset dword at +0x24), CTCCreatureModeManager::IsModeActive @ 0x0073A8A0 and AddMode @ 0x0073AE10,
// the group-tag component's virtual slot 31 (+0x7c) with the creature, CTCCreatureGroupTag::GetTagger
// @ 0x008138E0 and SetTagger @ 0x008137B0.
// Shape: the mode manager is an uninitialised local filled by the inlined lookup (miss path reads the slot);
// `if (!HasMode(1)) { StandModeAddedToCreature = true; AddMode(1); } else StandModeAddedToCreature = false;`
// then the slot-31 call, then `if (InitiatedTag || GetTagger() == 0) SetTagger(creature)` (bool read into al).
// Members are the engine header names (InitiatedTag +0x14, PTCGroupTag +0x18, StandModeAddedToCreature +0x28);
// the header flattens the base, so the class is modelled locally like its landed siblings.
// Header port (agent DEF70, 2026-12-09, run tag2): the row-local AI state-group / group-tag / mode-manager models replaced by the shared headers
//   (the define set of the landed sibling EvadeTarget 0x00934410, plus engine/CTCCreatureModeManager.h). Self and bytes unchanged.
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
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_SQUAREDMAGNITUDE_YX
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG
#define FABLE_RETAIL_KID_EVADE_PASS23
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureGroup.h"
#include "engine/CAIStateGroup_MinionKidGroupTag.h"

#include "engine/CTCCreatureGroupTag.h"
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER         // AddMode(unsigned long) 0x0073AE10
#include "engine/CTCCreatureModeManager.h"

void CAIStateGroup_MinionKidGroupTag::OnActivate()
{
    CTCCreatureModeManager* pmode_manager;
    GetCreature().GetTC(&pmode_manager);
    if (!pmode_manager->IsModeActive(1)) {
        StandModeAddedToCreature = true;
        pmode_manager->AddMode(1);
    } else {
        StandModeAddedToCreature = false;
    }
    PTCGroupTag->ActivateMember(&GetCreature());   // CTCCreatureGroup virtual slot 31 (+0x7c)
    if (InitiatedTag || PTCGroupTag->GetTagger() == 0)
        PTCGroupTag->SetTagger(&GetCreature());
}
