// CTCInventoryWeapons::ConstructScreenPC(NUISystem::CComponent* parent) -- builds the PC weapons screen: registers the screen and the hero with the UI manager, sorts the hero's items into melee / ranged weapons and augmentations, then fills the PC_SUB_LIST with the augmentation entry, the title, a melee and a ranged menu entry (guide text, subtitle, ring picture), all placed in the parent's PC_UI_FRAME, and per non-empty category a sub-list filled by ConstructWeaponItemEntriesPC
// Leaf: ?ConstructScreenPC@CTCInventoryWeapons@@UAEPAVCComponent@NUISystem@@PAV23@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C9A95, thiscall `ret 4`, no EH frame, biased frame (`push ebp ; lea ebp,[esp-74h] ; sub esp,0C8h`).
// Identity: slot 87 of the CTCInventoryWeapons vtable 0x01253FF4; Ego_r.pdb / FableWin.pdb ?ConstructScreenPC@CTCInventoryWeapons@@UAEPAVCComponent@NUISystem@@PAV23@@Z;
//   the PC twin of ConstructScreen 0x005C8459 (same TU, same shape devices; see that row's notes).
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
