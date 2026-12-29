// CThingFilter_IsAffectedByObstructions::operator()(const CThing&) const -- (anonymous-namespace filter) true unless the thing has a creature mode manager whose current mode is HitByEpicSpell (0x5f)
// Leaf: ??RCThingFilter_IsAffectedByObstructions@?A0x173e77ef@@QBE_NABVCThing@@@Z
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's pointer members m_pFirst/m_pLast are the header CArray base's begin() / end() (STLport vector start +0 / finish +4).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FDA20, 82 bytes, `ret 4`, ecx (the empty functor) unused.
// Identity (proven): its only caller 0x007FDAD0 is CFilter_Bind3<CThingFilter_IsNotList (0x006A7EB0), CThingFilter_IsWithinArea
//   (0x007FD830), this>::operator(); Ego_r.pdb's CTCDPhysicalObstruction TU instantiates exactly
//   GetAllThingsInRoughArea<..., CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea,
//   CThingFilter_IsAffectedByObstructions@?A0x6bf166b2> > and lists `??RCThingFilter_IsAffectedByObstructions@?A0x6bf166b2@@QBE_NABVCThing@@@Z`
//   right after IsWithinArea's operator(), the retail order here. Mode 0x5f is NCreatureMode::CModeHitByEpicSpell (its GetType
//   0x00741CC0 returns 0x5f).
// Callees: CVectorMap LowerBound 0x004365B0 (const), CTCCreatureModeManager::GetCurrentMode 0x0073A6E0, CModeBase::GetType (slot 1).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCreatureModeManager.h"

namespace {
class CThingFilter_IsAffectedByObstructions {
public:
    bool operator()(const CThing& thing) const;
};
bool CThingFilter_IsAffectedByObstructions::operator()(const CThing& thing) const
{
    if (thing.HasTC(TCI_ENTITY_MODE_MANAGER)
        && static_cast<const CTCCreatureModeManager&>(thing.GetTC(TCI_ENTITY_MODE_MANAGER)).GetCurrentMode().GetType() == 0x5f)
        return false;
    return true;
}
}
