// CTCInventoryWeapons::ConstructAugEntryPC(bool melee, std::vector<std::pair<long, long> >& augmentations, NUISystem::CViewport* viewport, NUISystem::CComponent* parent) -- the PC twin of ConstructAugEntry: the "Augment x<total>" PC menu entry with its left-description text, a PC_SUB_LIST with a title, a subtitle, and one entry per owned augmentation item (subtitle, icon, details text, add-child-augmentation / delete-all / augment actions); every child it adds is also registered as a position child of the given parent, which the add-child action carries as its parameter
// Leaf: ?ConstructAugEntryPC@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCViewport@NUISystem@@PAVCComponent@6@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C5F11, 1953 bytes, thiscall `ret 14h` (hidden result), no EH frame; biased frame
//   (`lea ebp,[esp-64h] ; sub esp,0B4h`): optimize("s",on), as the landed screens of this TU.
// Identity: Ego_r.pdb / FableWin.pdb ?ConstructAugEntryPC@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NAAV?$vector@...@PAVCViewport@NUISystem@@PAVCComponent@6@@Z
//   (Ego_r donor 0x0062AC7B, after ConstructAugEntry, the retail order); caller ConstructScreenPC 0x005C9A95.
// Callees: as ConstructAugEntry 0x005C574E, plus CAction::AddParam(CActionParam*, CCountedPointer<CAction>&) 0x0053FDE0 and the
//   parent's CComponent slot 124 AddPositionChild (+0x1F0, under a null test).
// Data: AUG_DESCRIPTION_STRING 0x013B8BB0, AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M / _R 0x013B8BB8 / 0x013B8BBC,
//   AUGMENTATIONS_MENU_ENTRY_NAME 0x013B8BC0 (the TU's anonymous-namespace CCharStrings, Ego_r.pdb initializer names).
// Shape: the console body with the PC templates; FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (visible release) as ConstructAugEntry;
//   the parent's CActionParam conversion (null-guarded) is loop-invariant and VC7.1 hoists it to the inner loop's preheader
//   (retail 0x005C6226), and the entry pointer stays in edi through the header part.
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00577AC0's copy (EXTRA_RULES 2026-12-18 pick-any debt).
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
