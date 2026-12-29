// CThingFilter_IsThrownByExplosion::operator()(const CThing&) const -- (anonymous-namespace filter) true when the thing has a creature mode manager whose current mode is ExplosiveForcePushed (0x42)
// Leaf: ??RCThingFilter_IsThrownByExplosion@?A0xadee8dee@@QBE_NABVCThing@@@Z
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's pointer members m_pFirst/m_pLast are the header CArray base's begin() / end() (STLport vector start +0 / finish +4).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080E400, 82 bytes, `ret 4`, ecx (the empty functor) unused.
// Identity (probable): the CTCDExplosion TU (Ego_r.pdb anon namespace ?A0x41ace303 holds CThingFilter_IsAffectedByExplosions,
//   CThingFilter_IsEvadeExplosion and CThingFilter_IsThrownByExplosion). Its only reference is the tail jump at 0x0080E475 from
//   0x0080E460 (`if (p && !(p->+0x91 & 1)) return (*this)(*p);`, the CThing* overload), and the inlined copies of this exact test
//   in ForEachIf<..., CThingFilter_IsThrownByExplosion, ...> 0x0080E530 / 0x0080E5D0 compare the mode with 0x42 too. Mode 0x42 is
//   NCreatureMode::CModeExplosiveForcePushed (its GetType 0x008680E0 returns 0x42). The PDB names no out-of-line
//   IsThrownByExplosion operator, so the name is probable rather than proven.
// Callees: CVectorMap LowerBound 0x004365B0 (const), CTCCreatureModeManager::GetCurrentMode 0x0073A6E0, CModeBase::GetType (slot 1).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCreatureModeManager.h"

namespace {
class CThingFilter_IsThrownByExplosion {
public:
    bool operator()(const CThing& thing) const;
};
bool CThingFilter_IsThrownByExplosion::operator()(const CThing& thing) const
{
    if (thing.HasTC(TCI_ENTITY_MODE_MANAGER)
        && static_cast<const CTCCreatureModeManager&>(thing.GetTC(TCI_ENTITY_MODE_MANAGER)).GetCurrentMode().GetType() == 0x42)
        return true;
    return false;
}
}
