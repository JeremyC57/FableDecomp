// CTCCombat::GetComboMaxStage() const (private): the highest stage of the current combo chain among the combat animations of the parent creature; 0 without a chain or without an animation.
// Leaf: ?GetComboMaxStage@CTCCombat@@ABEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00733910, length 64 bytes. No caller is left in Fable.exe (0x00733950 has it expanded). Name: all three PDBs.
// Callees: CThingCreatureBase::GetCombatAnimationSet 0x00663260, std::for_each<const pair<unsigned long, CAnimationEntry>*, CGetMaxComboStage> 0x00738F30.
// Layout: CTCCombat::ComboChainID +0x10 (-999 = no chain), ParentCreature +0x24.
// Shape: the ends of Anims are read as two plain pointers (engine/CAnimationSet.h, _ANIMS_ENDS). With Anims.begin() / Anims.end() VC7.1 gives another order: 64 to 83 bytes
//   in 40 trials, none of them the code of Fable.exe.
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
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CANIMATIONSET_ANIMS_ENDS
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CTCCOMBAT_GETCOMBOMAXSTAGE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
#include "engine/CGetMaxComboStage.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCombat.h"
#include "stlport/fable_algorithm.h"

long CTCCombat::GetComboMaxStage() const
{
    if (ComboChainID != -999) {
        const CAnimationSet& set = ParentCreature->GetCombatAnimationSet();
        long stage = std::for_each(set.First, set.Last, CGetMaxComboStage(ComboChainID)).GetResult();
        if (stage != -777)
            return stage;
    }
    return 0;
}
