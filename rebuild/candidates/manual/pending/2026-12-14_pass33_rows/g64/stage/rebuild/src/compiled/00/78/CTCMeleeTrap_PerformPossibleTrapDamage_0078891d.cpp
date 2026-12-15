#define FABLE_RETAIL_MELEE_TRAP_SEARCH_COPIES_PASS33
#define FABLE_RETAIL_CFILTER_BIND4_FORCEINLINE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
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
#define FABLE_RETAIL_CTHINGGAMEOBJECT_STATTYPEFLAGS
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
namespace NThingMap {class CThingMap;}
class CThing;
#include "stlport/fable_containers.h"

// Fidelity: the original POD copy, map erase, and const-thing insertion COMDATs use speed optimization.
// Other members in tc_trap.obj use the translation unit's size optimization.
#pragma optimize("s", off)
#pragma optimize("ty", on)
namespace std {
inline void* __fastcall __copy_trivial(const void* first, const void* last, void* result)
{
    return last == first ? result :
        static_cast<char*>(memmove(result, first, static_cast<const char*>(last) - static_cast<const char*>(first)))
            + (static_cast<const char*>(last) - static_cast<const char*>(first));
}
template<> inline vector<NThingMap::CThingMap*>::iterator
vector<NThingMap::CThingMap*>::erase(iterator first, iterator last)
{
    iterator result = static_cast<iterator>(__copy_trivial(last, this->_M_finish, first));
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
template<> inline void vector<const CThing*>::_M_insert_overflow(
    iterator position, const CThing* const& value, const __true_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    iterator newStart = this->_M_end_of_storage.allocate(len);
    iterator newFinish = static_cast<iterator>(__copy_trivial(this->_M_start, position, newStart));
    newFinish = fill_n(newFinish, fillLength, value);
    if (!atEnd)
        newFinish = static_cast<iterator>(__copy_trivial(position, this->_M_finish, newFinish));
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
template<> inline void vector<const CThing*>::push_back(const CThing* const& value)
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish, value);
        ++this->_M_finish;
    } else {
        _M_insert_overflow(this->_M_finish, value, _IsPODType(), 1, true);
    }
}
}
#pragma optimize("", on)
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
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"

// Fidelity: the three shared out-of-line copies use speed optimization. The
// component-presence check expands inside GetTC in the size-built caller.
#pragma optimize("s", off)
#pragma optimize("ty", on)
FABLE_FORCEINLINE bool CThing::HasTC(ETCInterfaceType type) const {return UsingComponents.test(type);}
inline C2DBoxI CThingSearchTools::GetMapwhoArea(const NThingMap::CThingMap& map,long layer,const C2DBoxI& area) const{
        const NThingMap::CLayerInfo& layer_info=NThingMap::LayerInfo[layer];
        C2DBoxI clipped_area;
        clipped_area.TLX=area.TLX>>layer_info.ScaleShift;
        clipped_area.TLY=area.TLY>>layer_info.ScaleShift;
        clipped_area.BRX=((area.BRX-1)>>layer_info.ScaleShift)+1;
        clipped_area.BRY=((area.BRY-1)>>layer_info.ScaleShift)+1;
        return clipped_area;
    }
inline const NThingMap::CThingMapCell& NThingMap::CThingMap::PeekCell(unsigned char layer, unsigned long x, unsigned long y) const{ return Cells[layer][MapwhoLevelInfo[layer].Extents.X*y+x]; }
#pragma optimize("",on)
namespace {
// Ego_d and FableWin put these one-byte function objects in the trap translation unit.
class CThingFilter_IsAbleToBeAttacked {
public:
    bool operator()(const CThing& thing) const {
        return NCreatureMode::IsAbleToBeAttacked(thing);
    }
};
class CThingFilter_IsAffectedByTraps {
public:
    bool operator()(const CThing& thing) const {
        const CTCCreatureModeManager* manager;
        if (thing.PeekTC(&manager) && manager->GetCurrentMode().GetType() == NCreatureMode::MODE_HIT_BY_EPIC_SPELL)
            return false;
        return true;
    }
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
