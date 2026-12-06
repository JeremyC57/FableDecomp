// CThing::OnCollision(ECollideType collide_type, const C3DVector&, const C3DVector&, CThing* thing) -- on the first collision phase, hands the colliding thing (fourth argument) to the assassin-rush component (type 0xA9) and to the type-0xA8 component when the thing carries them; a live thing is then put back on the manager's update list
// Leaf: ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_pThingManager (0x013B8A1C) is the private static CThing::PCurrentThingManager, read through the inline
//   static accessor GetPCurrentThingManager() as retail code outside CThing does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C8DA0, 161 bytes (+15 int3). `ret 10h`.
// Callees: CVectorMap::LowerBound(const long*) 0x0040F020 (x2, the key in a frame word), CTCAssassinRush::SetThingCollisionPtr
//          (CThing*) 0x004CBFB0, CTCBattleCharge::SetThingCollisionPtr(CThing*) 0x004CC000 (agent BEH16: FableWin one PDB; the
//          type-0xA8 = TCI_BATTLE_CHARGE component; was the made-up CTCCollisionHandler_0xA8::OnThingCollision; name only), CThingManager::AddToUpdateList(CThing*) 0x0051EC50
//          on CThing::GetPCurrentThingManager() (0x013B8A1C).
// Shape: the phase compare before the prologue; the presence bits for 0xA9/0xA8 both live in bitset word 5 (+0x34,
//        tested through ah: bits 9 and 8); each lookup is the inlined GetInterface (lower bound on the key word, end
//        when absent); Dead is bit 0 of the +0x91 flag byte; the other thing is kept in ebp for both calls.
// Agent BEH17 (2026-12-06), slot-41 unit (port, R522-7): the self is the PDB virtual
//   ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z (Ego_r 0x004CAC50 / FableWin 0x01CF9390), retail CThing vftable
//   0x01239ABC slot 41 = 0x004C8DA0 (RTTI). CThing is engine/CThing.h (_ORIGINAL_VTABLE declares slot 41; _GETTC_EXPANDED is the
//   inlined GetTC: presence bit, LowerBound 0x0040F020, the end-or-greater pick); COLLIDE_TYPE_THING_SOLID = 1 (engine/ECollideType.h);
//   TCI_ASSASSIN_RUSH 169 / TCI_BATTLE_CHARGE 168 (engine/ETCInterfaceType.h); CTCBattleCharge is engine/CTCBattleCharge.h
//   (FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR, run rsBD); AddToUpdateList is engine/CThingManager.h
//   FABLE_RETAIL_CTHINGMANAGER_ADDTOUPDATELIST (new, add-only).
// Agent BEH18 (2026-12-06, PRIORITY beh18): the local CTCAssassinRush declaration is gone. engine/CTCAssassinRush.h add-only
//   FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR declares StatGetInterfaceType (FableWin.pdb, one PDB set: TCI_ASSASSIN_RUSH 169) and
//   SetThingCollisionPtr 0x004CBFB0 (Ego_r.pdb + FableWin.pdb), so the assassin-rush lookup is the typed GetTC like the battle charge's.
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDTOUPDATELIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR
#define FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR
#include "fable_string.h"
#include "engine/ECollideType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CTCBattleCharge.h"
class CSpecialAbilitiesAssassinRushDef; class CCreatureActionBase; class CThingCreatureBase;
#include "engine/CTCAssassinRush.h"

void CThing::OnCollision(ECollideType collide_type, const C3DVector&, const C3DVector&, CThing* thing)
{
    if (collide_type == COLLIDE_TYPE_THING_SOLID) {
        CTCAssassinRush* assassin_rush;
        if (GetTC(&assassin_rush))
            assassin_rush->SetThingCollisionPtr(thing);
        CTCBattleCharge* battle_charge;
        if (GetTC(&battle_charge))
            battle_charge->SetThingCollisionPtr(thing);
    }
    if (!Dead)
        CThing::GetPCurrentThingManager()->AddToUpdateList(*this);
}
