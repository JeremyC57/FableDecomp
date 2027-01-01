// CTCInventoryWeapons::ConstructAugEntry(bool melee, std::vector<std::pair<long, long> >& augmentations, NUISystem::CViewport* viewport) -- builds the console "Augment x<total>" menu entry: its left-description text (ConstructAugmentationsLeftDescription, shown in the viewport), a UI_SUB_LIST with back / select / title children, a name text, and one action entry per owned augmentation item (name text, its inventory sprite, its details text in the viewport, and the add-child-augmentation / delete-all / augment actions); returns the entry
// Leaf: ?ConstructAugEntry@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCViewport@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C574E, 1987 bytes, thiscall `ret 10h` (hidden result), no EH frame; biased frame
//   (`lea ebp,[esp-68h] ; sub esp,0C0h`): optimize("s",on), as the landed screens of this TU.
// Identity: Ego_r.pdb / FableWin.pdb ?ConstructAugEntry@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NAAV?$vector@...@PAVCViewport@NUISystem@@@Z
//   (Ego_r donor 0x0062A4AE, after ConstructAugmentationsLeftDescription, the retail order); caller ConstructScreen 0x005C8459.
// Callees: CManager::GetInstance 0x0041E5F2 / CreateComponent 0x0041DB1D / CreateMenuEntryComponent 0x00428494,
//   ConstructAugmentationsLeftDescription 0x005C4F42, CTCInventoryStats::GetXString 0x005CC772, GFIntToWideString 0x00405F00,
//   CDataBank::GetTextBySymbol 0x009C95E0, CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C,
//   GetSubDef<CAugmentationDef> 0x0042B248, CTCInventoryItem::GetDescription 0x005D95C0 / GetDetails 0x005D9630 (static __fastcall),
//   CCountedPointer<CComponent>(T*) 0x00429C15 / copy 0x00428928 / Reset 0x00429C6F / ReleaseData 0x004291DE,
//   CCountedPointer<CList>::ShareData 0x00429486 / ReleaseData 0x00429288, CCountedPointer<CText>::ShareData 0x00429460 / ReleaseData
//   0x0042925C, CAction() 0x0042BE50 + CCountedPointer<CAction>(T*) 0x0042AA29 / ReleaseData 0x00429160, operator new 0x00BFEA1A,
//   list<CActionParam*>::push_back 0x0042B646, list<long>::push_back 0x0042B687; component slots 59 AddChild, 65 GetType,
//   66 AddAction, 83 SetName, CViewport 142 AddFakeChild, CText 144 SetValue, CSprite 145 SetGraphicIndex, CList 145
//   AddNonScrollingChild, 152 AddScrollingChildAndSetOffsets, 156 InitialiseOffsets.
// Data: the TU's anonymous-namespace CCharStrings (Ego_r.pdb dynamic-initializer names, retail order and literals):
//   AUG_DESCRIPTION_STRING 0x013B8BB0 "Augmentation_Descriptions", AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M / _R 0x013B8BB8 / 0x013B8BBC,
//   AUGMENTATIONS_MENU_ENTRY_NAME 0x013B8BC0; floats 0.6666667f 0x012544AC, 25.0f 0x0123003C; CActionParamULONG vtable 0x0122F844.
// Shape: the def lookups are the same-TU template bodies; FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (the release body visible: VC7.1
//   still calls it out of line, but ShareData's mod/ref summary then leaves the sub-list's counted pointer uncaptured, so its CList
//   pointer stays in edi from 0x005C598C through the loop as in retail, and the -1 length goes back to an immediate). The augment
//   action's own-entry parameter is the CActionParam base of the entry by reference (no null test, retail 0x005C5DCB `add eax,18h`);
//   the delete action's is the item entry pointer (null-guarded `neg/sbb/and`, 0x005C5D60).
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00577AC0's copy (EXTRA_RULES 2026-12-18 pick-any debt).
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
