// CTCInventoryWeapons::ConstructAugmentationsLeftDescription(CWideString& text, std::vector<std::pair<long, long> >& augmentations, bool melee) -- appends one "<augmentation title> x<count>" line per augmentation type the hero owns (counts summed per type through a map), then the melee or ranged augment guide text
// Leaf: ?ConstructAugmentationsLeftDescription@CTCInventoryWeapons@@QAEXAAVCWideString@@AAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C4F42, 1514 bytes, thiscall `ret 0Ch`, no EH frame; biased frame (`push ebp ; lea ebp,[esp-6Ch] ;
//   sub esp,0D8h`): optimize("s",on), as the landed screens of this TU (0x005C8459).
// Identity: Ego_r.pdb / FableWin.pdb ?ConstructAugmentationsLeftDescription@CTCInventoryWeapons@@QAEXAAVCWideString@@AAV?$vector@...@_N@Z
//   (Ego_r donor 0x00629E9C, between RefreshWeaponDescriptions and ConstructAugEntry, the retail order); callers
//   RefreshAugmentationsLeftDescriptions 0x005C69AA (true for the "_M" components, false for "_R") and ConstructAugEntry(PC)
//   0x005C574E / 0x005C5F11. The bool picks TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_AUGMENT (true) / _RANGED_AUGMENT (false).
// Callees: CTCInventoryStats::GetXString 0x005CC772, map<EObjectAugmentationType,long>() 0x004DF8E9, CTCBase::GetDefinitionManager
//   0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CAugmentationDef> 0x0042B248, the tree's _M_find 0x005CC04A /
//   insert_unique 0x004E9442 / destructor 0x004DD3AD, _Rb_global<bool>::_M_increment 0x004292C0, CCharString(const char*, long)
//   0x0099EBF0, GFIntToWideString 0x00405F00, CDataBank::GetTextBySymbol 0x009C95E0, operator+(CWideString) 0x0099BE70,
//   CWideString::operator+= 0x0099B8D0, ~CWideString 0x0099B510, ~CCharString 0x0099EAE0.
// Data: 0x013B8BA8 `anonymous namespace'::NEWLINE (L"\n"); title symbols 0x01254410 .. 0x012542D8, guide symbols 0x012542AC / 0x01254280.
// Shape: the def lookups are the same-TU template bodies (as the landed 0x005C7452 / 0x005C8459), so the def pointers stay unaliased;
//   the absent type is inserted through std::make_pair (the pair<EObjectAugmentationType,long> temporary converted to the map's
//   value_type: VC7.1 then loads the count once before the found/absent branch, retail's `mov ecx,[ecx+ebx*8+4]` at 0x005C4FC7);
//   the guide symbol is a named CCharString (its own frame node: retail's 0xD8 frame, the CCharString at [ebp+50h]); the switch
//   cases are in retail's block order (the per-case bit values: 8,4,2,1,0x10,0x80,0x40,0x20).
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00577AC0's copy (EXTRA_RULES 2026-12-18 pick-any debt).
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
