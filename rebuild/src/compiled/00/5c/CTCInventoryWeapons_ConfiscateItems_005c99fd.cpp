// CTCInventoryWeapons::ConfiscateItems(const vector<NInventory::CItem>& items) -- confiscates the items through the base inventory,
//   remembering the def index of each active weapon that the confiscation took away, then refreshes the sheathed weapons
// Leaf: ?ConfiscateItems@CTCInventoryWeapons@@MAEXABV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C99FD, length 152 bytes (`ret 4`). Size TU. Slot 85 of CTCInventoryWeapons' vtable 0x01253FF4.
// Callees: CTCInventoryWeapons::RefreshActiveWeaponData() const @ 0x005C30D3, IS_THING_ALIVE<CIntelligentPointer<CThing> > @ 0x004CC340,
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50, NInventory::CTCInventoryBase::ConfiscateItems @ 0x005BFB01 (qualified base call),
//   CTCInventoryWeapons::RefreshSheathedWeapons() @ 0x005C9962.
// Shape: the two def indices are locals preset to 0 (ebx / edi) and read from the live weapon things (CThing +0x8C, a word); after the
//   base call a positive index whose weapon is no longer alive is stored.
// Port (agent DEF39, 2026-12-07, F38-2): onto engine/CTCInventoryWeapons.h (members at the retail offsets; _METHODS declares
//   RefreshActiveWeaponData / RefreshSheathedWeapons; add-only FABLE_RETAIL_CTCINVENTORYWEAPONS_CONFISCATEITEMS declares the protected
//   override), engine/NInventory_CTCInventoryBase.h (_VTABLE: base slot 85, protected, the PDB const vector<CItem>& parameter) and
//   engine/CThing.h (GetDefGlobalIndex). Was ?ConfiscateItems@CTCInventoryWeapons@@QAEXABUCItemVector@@@Z over row-local models, binding
//   the made-up ?ConfiscateItems@CTCInventoryBase_Retail@@QAEXABUCItemVector@@@Z to 0x005BFB01. Names: Ego_r.pdb + FableWin.pdb (self,
//   ?ConfiscateItems@CTCInventoryBase@NInventory@@MAEXABV?$vector@...@Z); IS_THING_ALIVE: FableWin.pdb, declared as the landed
//   CTCInventoryWeapons rows declare it (the out-of-line instance 0x004CC340).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_CONFISCATEITEMS
#include "engine/CTCInventoryWeapons.h"
template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340

void CTCInventoryWeapons::ConfiscateItems(const std::vector<NInventory::CItem>& items)
{
    RefreshActiveWeaponData();
    long meleeDefIndex = 0;
    if (IS_THING_ALIVE(PActiveMeleeWeapon))
        meleeDefIndex = PActiveMeleeWeapon->GetDefGlobalIndex();
    long rangedDefIndex = 0;
    if (IS_THING_ALIVE(PActiveRangedWeapon))
        rangedDefIndex = PActiveRangedWeapon->GetDefGlobalIndex();
    NInventory::CTCInventoryBase::ConfiscateItems(items);
    if (meleeDefIndex > 0 && !IS_THING_ALIVE(PActiveMeleeWeapon))
        ConfiscatedActiveMeleeWeaponDefIndex = meleeDefIndex;
    if (rangedDefIndex > 0 && !IS_THING_ALIVE(PActiveRangedWeapon))
        ConfiscatedActiveRangedWeaponDefIndex = rangedDefIndex;
    RefreshSheathedWeapons();
}
