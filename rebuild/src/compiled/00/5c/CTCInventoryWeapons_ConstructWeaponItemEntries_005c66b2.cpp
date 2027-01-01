// CTCInventoryWeapons::ConstructWeaponItemEntries(std::vector<std::pair<long,long> >& items, NUISystem::CList* list, CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager, NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage, CCountedPointer<NUISystem::CComponent>& title) -- fills a console weapon sub-list: splits the weapon items by the first item's kind (melee: light weapons, then the rest; ranged: weapons of type 3, then the rest), builds the wield entry and hands both groups to FinalConstructWeaponItemEntries, the second with the entry offset
// Leaf: ?ConstructWeaponItemEntries@CTCInventoryWeapons@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@AAV?$CCountedPointer@VCComponent@NUISystem@@@@PAVCComponent@5@PAVCManager@5@PAVCViewport@5@AAV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@M2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C66B2, 758 bytes, thiscall `ret 24h`. Frame-pointer size TU: optimize("s", on).
// Identity: Ego_r.pdb / FableWin.pdb ?ConstructWeaponItemEntries@CTCInventoryWeapons@@AAE... (private; the landed ConstructScreen
//   0x005C8459 calls it for the melee and ranged sub-lists); Ego_r donor 0x0062BB7A.
// Callees: CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CWeaponDef> 0x0042B1A6,
//   CTCWeapon::IsMeleeWeaponClass 0x005DA510, vector<pair<long,long> >::push_back 0x005947B6, ConstructWieldEntry 0x005C323A,
//   FinalConstructWeaponItemEntries 0x005C3E91, CCountedPointer<CComponent>::ReleaseData 0x004291DE, free 0x00BFEA14.
// Shape: the def lookups are the same-TU template bodies; FinalConstructWeaponItemEntries (which retail's TU defines above this row,
//   Ego_r donor order) stands above it in the unit, so VC7.1 sees that it only reads the items and keeps the second group's end pointer in
//   edi across the first call (`sub edi,[ebp-24h]`) as retail does; the wield entry lives in its own block (that lets the frame packer
//   overlap it with the loop's def pointers: the 0x30 frame). The two group vectors of each branch are zeroed above the branch
//   (hoisted identical code). The second call's entry offset is the size of the vector it builds in the ranged branch, as retail
//   computes it (`sub edi,[ebp-24h]` on the second group in both branches).
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00577AC0's copy (EXTRA_RULES 2026-12-18 pick-any debt).
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
