// CAIStateGroup_BanditSitRoundCampfire::InitCreaturePosition() -- place the bandit next to a random campfire of its village (when the state group can run and the bandit belongs to a village with campfires; the chosen campfire must be alive)
// Leaf: ?InitCreaturePosition@CAIStateGroup_BanditSitRoundCampfire@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093AA40, 298 bytes, `ret`; vtable 0x0128B78C slot 3.
// Shape: FableWin.pdb /Od 0x02B7D360 statement for statement, Ego_d.pdb locals (tc_village_member, village_campfires, i, random_campfire, n).
// Callees: IsRunnable (slot 11), CTCVillageMember::GetPVillage 0x007EE540 (twice), the list copy ctor 0x00618DA0, list::size 0x00615220,
//   CAIStateGroupBase::GetPWorldSeed 0x008FCFD0, GFRandom 0x004CDAE0, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos
//   0x004C73D0, CThingCreatureBase::AutoPlaceNear 0x00665DF0, list clear 0x004B8050 + free (the list dtor).
// Header opt-ins: new add-only FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITCREATUREPOSITION (the override declaration); existing
//   FABLE_RETAIL_GFRANDOM_OUTOFLINE (retail calls 0x004CDAE0) and FABLE_RETAIL_CTHINGCREATUREBASE_AUTOPLACENEAR; the rest as the landed
//   same-class GetPNearCampfire 0x0093AB70.
// Grade: RELOCATION_MATCH (b1208 run 19)
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_GFDEBUGPDYNAMICCAST_ASSERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_SUB
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_PEEKCAMPFIRES_PASS26
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITCREATUREPOSITION
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_CTHINGCREATUREBASE_AUTOPLACENEAR
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CAIStateGroup_BanditSitRoundCampfire.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/GFRandom.h"

bool CAIStateGroup_BanditSitRoundCampfire::InitCreaturePosition()
{
    if (IsRunnable()) {
        const CTCVillageMember* tc_village_member;
        if (GetCreature().PeekTC(&tc_village_member)) {
            if (tc_village_member->GetPVillage()) {
                std::list<CIntelligentPointer<CThing> > village_campfires(tc_village_member->GetPVillage()->PeekVillageCampfires());
                if (village_campfires.size()) {
                    std::list<CIntelligentPointer<CThing> >::iterator random_campfire = village_campfires.begin();
                    long n = GFRandom(village_campfires.size(), GetPWorldSeed());
                    for (long i = 0; i < n; ++i)
                        ++random_campfire;
                    if (IS_THING_ALIVE(*random_campfire))
                        return GetCreature().AutoPlaceNear((*random_campfire)->GetPos(), 6.0f);
                }
            }
        }
    }
    return false;
}