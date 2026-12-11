// Leaf: ?PerformPossibleTrapDamage@CTCMeleeTrap@@AAEXMM@Z
// Flags: /Gr /Os
// Retail extent 466 bytes. Ego_d and FableWin identify this function in tc_trap.obj.
// Inline-budget: the stock Find and ToC2DCoordI inline opt-ins retain their retail call boundaries.
// Fidelity: the retail primary and the two transform copies have frame pointers.
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29

#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE

#define FABLE_RETAIL_MELEE_TRAP_PERFORM_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_VSLOTS3
#define FABLE_RETAIL_MELEE_STRIKE_DAMAGE_PASS31
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
#define FABLE_RETAIL_IS_THING_ALIVE

#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCMeleeTrap.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CThingGameObject.h"
#include "engine/ThingAlive.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind4.h"
#include "engine/C2DBoxI.h"
#include "fable_assert.h"

namespace {
// Ego_d and FableWin put these one-byte function objects in the trap translation unit.
class CThingFilter_IsAbleToBeAttacked {
public:
    bool operator()(const CThing&) const;
};
class CThingFilter_IsAffectedByTraps {
public:
    bool operator()(const CThing&) const;
};
class CGetThingFromIntelligentPointer {
public:
    const CThing* operator()(const std::pair<CIntelligentPointer<CThing>, long>& entry) const {
        return entry.first.Get();
    }
    const CThing* operator()(const CIntelligentPointer<CThing>& entry) const {
        return entry.Get();
    }
};
}
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#include "stlport/fable_algorithm.h"
inline ETCInterfaceType __fastcall CTCWeaponTrail::StatGetInterfaceType() { return TCI_WEAPON_TRAIL; }
typedef std::vector<std::pair<C3DVector, C3DVector> > CPointPairVector;

// Fidelity: tc_trap.obj retains a frame pointer for the primary loop.
#pragma optimize("y", off)
void CTCMeleeTrap::PerformPossibleTrapDamage(float attack_point_radius, float damage_caused)
{
    CTCWeaponTrail* ptc_weapon_trail;
    if (GetParentThing().GetTC(&ptc_weapon_trail)) {
        std::vector<CPointPairVector> all_trail_lists;
        ptc_weapon_trail->GetAllTrailsLastWeaponTrailPoints(all_trail_lists);
        std::vector<const CThing*> do_not_hit_things;
        std::transform(HitThings.begin(), HitThings.end(), std::back_inserter(do_not_hit_things), CGetThingFromIntelligentPointer());
        std::transform(ImmuneThings.begin(), ImmuneThings.end(), std::back_inserter(do_not_hit_things), CGetThingFromIntelligentPointer());
        std::vector<CThingGameObject*> things;
        GetWorld().GetThingSearchTools().GetAllThingsInRoughArea<CThingGameObject>(
            C2DBoxI(GetParentThing().GetPos().ToC2DCoordI(), (long)GetTrapDef().TriggerRadius),
            GFFilter_Bind4(CThingFilter_IsNotList(do_not_hit_things), CThingFilter_IsAbleToBeAttacked(),
                std::not1(CThingFilter_HasTC(TCI_SHOT_DEFINITION)), CThingFilter_IsAffectedByTraps()), things);
        if (false) {} else for (std::vector<CThingGameObject*>::iterator it = things.begin(); it != things.end(); ++it) {
            CThingGameObject* pthing = *it;
            FABLE_RETAIL_ASSERT(IS_THING_ALIVE(pthing));
            if (false) {} else for (std::vector<CPointPairVector>::iterator list_it = all_trail_lists.begin(); list_it != all_trail_lists.end(); ++list_it) {
                CPointPairVector& this_trail_list = *list_it;
                if (false) {} else for (long c1 = 1; c1 < this_trail_list.size(); ++c1)
                    ProcessPossibleStrike(attack_point_radius, damage_caused, this_trail_list[c1 - 1], this_trail_list[c1], *pthing);
            }
        }
    }
}

// Fidelity: restore the frame-pointer setting of the independent STLport destructor owner.
#pragma optimize("y", on)
