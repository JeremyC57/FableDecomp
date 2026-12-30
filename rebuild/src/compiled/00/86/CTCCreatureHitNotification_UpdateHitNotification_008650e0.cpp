// CTCCreatureHitNotification::UpdateHitNotification() -- erase every hit flash created before the current world frame
// Leaf: ?UpdateHitNotification@CTCCreatureHitNotification@@QAEXXZ
// Retail 0x008650E0, 0xC4 bytes, __fastcall plain `ret`. PDB (Ego_r): ?UpdateHitNotification@CTCCreatureHitNotification@@QAEXXZ.
// Caller: CThingCreatureBase::WorldUpdate @ 0x006666A0 (landed; "component 0xCD's update"), behind HasTC(0xCD).
// Callees: CTCBase::GetWorld() @ 0x00686A70, the static CWorld::GetFrame() @ 0x0049D870, STLport
// list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::operator=(const list&) @ 0x0076FF90 (catalog
// "std::vector<CLipSyncPhoneme>::operator=" is propagated), free @ 0x00BFEA14.
// Classes: engine/CTCCreatureHitNotification.h, engine/CEnginePrimitiveWeaponTrail.h, engine/CWorld.h and the shared vector and list; all were local views.
// Shape: the erase-or-advance loop `it = Flashes.erase(it)` / `++it` over the inline STLport vector::erase (`if (pos + 1 !=
// end()) __copy(pos + 1, finish, pos)` with the element assignment = list operator= + the frame word, `--finish`,
// `_Destroy(finish)` = the inline list destructor: clear() then the sentinel's null-tested deallocate).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_UPDATE_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_WEAPON_TRAIL_LIST_BASE_DTOR_SIZE_BODY
#include "fable_string.h"
#include "engine/CTCCreatureHitNotification.h"
#include "engine/CWorld.h"
typedef std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> CWeaponTrailList;
template <> CWeaponTrailList& CWeaponTrailList::operator=(const CWeaponTrailList&);   // 0x0076FF90

void CTCCreatureHitNotification::UpdateHitNotification()
{
    long frame = GetWorld().GetFrame();
    for (std::vector<NCreatureHitNotification::CFlash>::iterator it = Flashes.begin(); it != Flashes.end(); ) {
        if (it->CreationFrame < frame)
            it = Flashes.erase(it);
        else
            ++it;
    }
}
