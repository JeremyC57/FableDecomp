// CThingFilter_IsAffectedByTraps::operator()(CThing* thing) -- false only when the thing's interface-0x31 component reports an object of type 0x5F; true otherwise (a frame-pointer, size-optimised twin of 0x0080E480)
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); map pointer made const (the row grades the const LowerBound).
// Naming wave 18: the interface-presence stand-in CInterfaceBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007892EA, length 87 bytes.
// Callees: std::bitset<..>::test @ 0x00410DE0 (out of line in this TU), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// @ 0x004365B0, the component's object accessor @ 0x0073A6E0 (propagated label "CPixelShader::CountReferences"),
// then that object's virtual slot 1 (a type id).
// Shape: the TU is size-optimised with a frame pointer (`push ebp ; mov ebp,esp` and `push dword` style) =
// `#pragma optimize("y", off)` + `#pragma optimize("s", on)`: the bitset test is not inlined, the key is homed in the
// dead `thing` slot ([ebp+8]), `add esi,44h` re-uses the thing register for the map, and the two exits share one tail.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/007892ea (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_MELEE_TRAP_SEARCH_COPIES_PASS33
#define FABLE_RETAIL_CFILTER_BIND4_FORCEINLINE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
// Leaf: ??RCThingFilter_IsAffectedByTraps@?A0xedf0dd2a@@QBE_NABVCThing@@@Z
// Flags: /Gr /Os
// Ego_d and FableWin identify the trap search and its private filters in tc_trap.obj.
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
}
namespace {
typedef bool (CThingFilter_IsAffectedByTraps::*AffectedPredicate)(const CThing&) const;
static AffectedPredicate const& predicate=&CThingFilter_IsAffectedByTraps::operator();
}
