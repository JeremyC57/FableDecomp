// CTCCombat::GetBlockingAnimationEntry() const: a random "BLOCK_IDLE" combat animation of the parent creature, or its plain BLOCK_IDLE animation when it has no combat variant.
// Leaf: ?GetBlockingAnimationEntry@CTCCombat@@QBEABVCAnimationEntry@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00733690, length 184 bytes. Caller: 0x008D8DD0. Name: all three PDBs.
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, CThingCreatureBase::GetPossibleCombatAnimations 0x006668A0, CTCBase::GetPWorldSeed 0x00686DA0, GFROR13 0x00497890 (GFRandom
//   expanded), CThingCreatureBase::GetAnimFromName 0x00662A00, free 0x00BFEA14 (the vector).
// Layout: CTCCombat::ParentCreature +0x24. FableWin.pdb's function also checks IsBlocking() and the parent pointer; both are debug checks only.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_POSSIBLECOMBATANIMS
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCCOMBAT_GETBLOCKINGANIMATIONENTRY_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCombat.h"
#include "engine/GFRandom.h"

const CAnimationEntry& CTCCombat::GetBlockingAnimationEntry() const
{
    CCharString name("BLOCK_IDLE", -1);
    std::vector<const CAnimationEntry*> anims;
    ParentCreature->GetPossibleCombatAnimations(name, anims);
    if (!anims.empty())
        return *anims[GFRandom(anims.size(), GetPWorldSeed())];
    return ParentCreature->GetAnimFromName(name, 0);
}
