// CTCInventoryWeapons::ConstructScreen(NUISystem::CComponent* parent) -- builds the console weapons screen: sorts the hero's items into melee / ranged weapons and augmentations, then the UI_LIST_WEAPONS list with the augmentation entry, a melee and a ranged menu entry (guide text, subtitle, ring picture) and, per non-empty category, a sub-list filled by ConstructWeaponItemEntries
// Leaf: ?ConstructScreen@CTCInventoryWeapons@@UAEPAVCComponent@NUISystem@@PAV23@@Z
// Shape notes (agentSCR, RELOCATION_MATCH): the def lookups GetDef<T> / GetSubDef<T> and the two builders ConstructAugEntry / ConstructWeaponItemEntries are visible in the TU (retail compiles them above ConstructScreen: Ego_r.pdb donor order), so the def pointers, vectors and counted pointers they get stay uncaptured (in-place `dec [ecx+4] ; jne` releases, the 0xE0 frame); the CCountedPointer(T*) ctor is the visible noinline COMDAT (FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR); the def releases use FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE (`damage = shot->HitThingDamage` loads before the release). The melee / ranged damage blocks are the bodies of GetActiveMeleeWeaponDamage 0x005C4769 / GetActiveProjectileWeaponDamage 0x005C3180, which retail expands here (both are called out of line only from 0x0042367A / 0x00423681); written out, as a call they stay calls.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C8459, 3235 bytes, thiscall `ret 4`, no EH frame. Biased frame (`push ebp ; lea ebp,[esp-74h] ;
//   sub esp,0E0h`): optimize("s",on) alone (as the landed CTCInventoryAbilities::ConstructScreen 0x005F519F).
// Identity: slot 77 of the CTCInventoryWeapons vtable 0x01253FF4 (cell 0x01254128); Ego_r.pdb / FableWin.pdb
//   ?ConstructScreen@CTCInventoryWeapons@@UAEPAVCComponent@NUISystem@@PAV23@@Z; the console twin of ConstructScreenPC 0x005C9A95 (slot 87).
// Models: engine/CWeaponDef.h (new: Class +0x2C, Shot +0xA0), engine/CThingShotDef.h (HitThingDamage +0x54), engine/CTCInventoryWeapons.h (new).
// Callees: CGameDefinitionManager::Get 0x0044C6B0, GetGlobalIndexFromClassIndex 0x009AD390, GetDef<CUIMiscThingsDef> 0x0042B312,
//   list<CComponent*>::clear 0x0042A18F, GetAllItems 0x005BF482, CTCBase::GetDefinitionManager 0x006869D0, GetDef 0x0042AF3C,
//   GetSubDef<CWeaponDef> 0x0042B1A6, CTCWeapon::IsMeleeWeaponClass 0x005DA510, CTCInventoryItem::IsAugmentation 0x005D9870,
//   vector<pair<long,long> >::push_back 0x005947B6, CManager::GetInstance 0x0041E5F2 / CreateComponent 0x0041DB1D /
//   CreateMenuEntryComponent 0x00428494 / SetNumberAugmentations (slot 30), ConstructAugEntry 0x005C574E, map clear 0x004DB806,
//   CTCInventoryStats::GetXString 0x005CC772, GFIntToWideString 0x00405F00, CDeletion 0x0042BED4 / 0x0042CD84,
//   IS_THING_ALIVE 0x004CC340, GetPItem 0x00A01B50, CThing::PeekTC (expanded; const CVectorMap::LowerBound 0x004365B0), CTCWeapon::GetDamage 0x005DAAA0, GetPDefFromGlobalIndex 0x009AD9E0,
//   ConstructWeaponItemEntries 0x005C66B2.
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
