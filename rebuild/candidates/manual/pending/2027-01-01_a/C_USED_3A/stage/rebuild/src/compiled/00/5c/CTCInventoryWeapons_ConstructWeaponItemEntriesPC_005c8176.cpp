// CTCInventoryWeapons::ConstructWeaponItemEntriesPC(std::vector<std::pair<long,long> >& items, NUISystem::CList* list, CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager, NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage, CCountedPointer<NUISystem::CComponent>& title) -- fills a PC weapon sub-list: splits the weapon items by the first item's kind (melee: light weapons, then the rest; ranged: weapons of type 3, then the rest) and hands both groups to FinalConstructWeaponItemEntriesPC with an empty wield entry, the second with the entry offset
// Leaf: ?ConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@AAV?$CCountedPointer@VCComponent@NUISystem@@@@PAVCComponent@5@PAVCManager@5@PAVCViewport@5@AAV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@M2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C8176, 737 bytes, thiscall `ret 24h`. Frame-pointer size TU: optimize("s", on).
// Identity: Ego_r.pdb / FableWin.pdb ?ConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAE... (private; called by the landed
//   ConstructScreenPC 0x005C9A95); Ego_r donor 0x0062C1D1. The PC twin of ConstructWeaponItemEntries 0x005C66B2: the same body with
//   a default-constructed (empty) wield entry instead of ConstructWieldEntry and the PC builder 0x005C47D5.
// Callees: CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CWeaponDef> 0x0042B1A6,
//   CTCWeapon::IsMeleeWeaponClass 0x005DA510, vector<pair<long,long> >::push_back 0x005947B6, FinalConstructWeaponItemEntriesPC
//   0x005C47D5, CCountedPointer<CComponent>::ReleaseData 0x004291DE, free 0x00BFEA14.
// Shape: as 0x005C66B2 (same-TU template bodies; the PC builder 0x005C47D5 above it in the unit only reads the items, which keeps
//   the second group's end in ebx across the first call; the empty wield entry lives in its own block).
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00577AC0's copy (EXTRA_RULES 2026-12-18 pick-any debt).
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
