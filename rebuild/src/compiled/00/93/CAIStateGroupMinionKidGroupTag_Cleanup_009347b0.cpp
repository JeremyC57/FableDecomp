// CAIStateGroup_MinionKidGroupTag::Cleanup() -- leave the tag game, drop the stand mode if this state group added it,
// Leaf: ?Cleanup@CAIStateGroup_MinionKidGroupTag@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// and remember a randomised "last played" frame (now + up to 2 seconds of frames).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009347B0, length 180 bytes (+ int3 padding). Vtable slot 9.
// Callees: the group-tag component's virtual slot 29 (+0x74) with the creature, CVectorMap::LowerBound @ 0x0040F020
// (inlined GetInterface, type 0x31 = CTCCreatureModeManager, bit 17 of the bitset dword at +0x24; miss path reads
// the never-written out slot), CTCCreatureModeManager::RemoveMode @ 0x0073ABA0, CAIStateGroupBase::GetPWorldSeed
// @ 0x008FCFD0, GFROR13 @ 0x00497890, CWorld::GetFrame @ 0x0049D870; frames-per-second long @ 0x01375550.
// Shape: the frame rate is read before the seed call, `add edi,edi` = 2 seconds; the random number is drawn before the frame counter is read.
// The classes come from the shared headers (the define set of the landed sibling 0x00934120 OnActivate).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED        // GetTC(id, out), expanded in line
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
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER         // RemoveMode(unsigned long) 0x0073ABA0
#include "engine/CTCCreatureModeManager.h"

long __fastcall GFROR13(unsigned long);   // 0x00497890

namespace {
// One step of the world's random numbers, scaled to 0 .. range - 1.
inline unsigned long RandomBelow(unsigned long* seed, unsigned long range)
{
    unsigned long next = *seed * 0x24A1U + 0x24DFU;
    *seed = next;
    unsigned long rotated = GFROR13(next);
    *seed = rotated;
    if (range != 0)
        return rotated % range;
    return 0;
}
}

void CAIStateGroup_MinionKidGroupTag::Cleanup()
{
    PTCGroupTag->RemoveMember(&GetCreature());
    if (StandModeAddedToCreature) {
        CTCCreatureModeManager* pmode_manager;
        GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &pmode_manager);
        pmode_manager->RemoveMode(1);
    }
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    unsigned long* seed = GetPWorldSeed();
    FrameLastPlayedIn = CWorld::GetFrame() + RandomBelow(seed, framesPerSecond * 2);
}
