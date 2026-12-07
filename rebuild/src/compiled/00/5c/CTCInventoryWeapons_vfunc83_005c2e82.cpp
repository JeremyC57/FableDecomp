// CTCInventoryWeapons::OnItemReturnedToInventory(CThing&) -- slot 83: a returned thing that is one of the active weapons (or matches a
//   confiscated weapon def) is put in limbo; any other thing goes to the base inventory's handling
// Leaf: ?OnItemReturnedToInventory@CTCInventoryWeapons@@MAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2E82, 89 bytes. Slot 83 of CTCInventoryWeapons' vtable 0x01253FF4.
// Callees: the free comparison operator==<CThing>(const CBaseObject*, const CIntelligentPointer<CThing>&) @ 0x005CBDFA (ecx = the
//   thing, edx = the pointer; the `!=` twin is 0x005CBDD2), CThing::SetInLimbo(bool) @ 0x004C8CF0, the base slot 83
//   NInventory::CTCInventoryBase::OnItemReturnedToInventory @ 0x005BF4ED (qualified call).
// Shape: a four-way `||` -- two comparisons (`lea edx,[esi+134h]` / `lea edx,[esi+141h]`, `mov ecx,edi`), then the thing's def index
//   read once (`movzx eax,word ptr [edi+8Ch]`) and compared with both confiscated indices -- whose all-false fall-through is the base
//   call and whose true exit is `push 1 ; mov ecx,edi ; call SetInLimbo`. Size TU.
// Port (agent DEF39, 2026-12-07, F38-2): onto engine/CTCInventoryWeapons.h (PActiveMeleeWeapon +0x134, PActiveRangedWeapon +0x141,
//   Confiscated*DefIndex +0x160 / +0x164; add-only FABLE_RETAIL_CTCINVENTORYWEAPONS_ONITEMRETURNED declares the protected override),
//   engine/NInventory_CTCInventoryBase.h (_VTABLE: base slot 83, protected) and engine/CIntelligentPointer.h (_EQUAL_RAW_ITEM_FIRST: the
//   out-of-line operator==). Was ?vfunc_83@CTCInventoryWeapons@@QAEXPAVCThing@@@Z over a row-local model, binding the made-up
//   ?vfunc_83@CTCInventoryBase_Retail@@QAEXPAVCThing@@@Z (0x005BF4ED) and ?IsThing@CTCInventoryWeapons@@SI_NPAVCThing@@PAUCIntelligentPointer@@@Z
//   (0x005CBDFA). Names: Ego_r.pdb + FableWin.pdb ?OnItemReturnedToInventory@CTCInventoryWeapons@@MAEXAAVCThing@@@Z and
//   ?OnItemReturnedToInventory@CTCInventoryBase@NInventory@@MAEXAAVCThing@@@Z; FableWin.pdb (one PDB)
//   ??$?8VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_ONITEMRETURNED
#include "engine/CTCInventoryWeapons.h"

void CTCInventoryWeapons::OnItemReturnedToInventory(CThing& thing)
{
    if (&thing == PActiveMeleeWeapon || &thing == PActiveRangedWeapon
        || thing.GetDefGlobalIndex() == ConfiscatedActiveMeleeWeaponDefIndex || thing.GetDefGlobalIndex() == ConfiscatedActiveRangedWeaponDefIndex)
        thing.SetInLimbo(true);
    else
        NInventory::CTCInventoryBase::OnItemReturnedToInventory(thing);
}
