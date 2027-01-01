// CTCInventoryWeapons::FinalConstructWeaponItemEntriesPC(std::vector<std::pair<long, long> >& items, NUISystem::CList* list, CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager, NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage, CCountedPointer<NUISystem::CComponent>& title, CCountedPointer<NUISystem::CComponent>& wieldEntry, unsigned long offset) -- PC twin of FinalConstructWeaponItemEntries: per weapon item it also rebuilds the wield entry for the weapon's kind and adds the parent's PC_UI_FRAME to the mesh, description and name actions
// Leaf: ?FinalConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@AAV?$CCountedPointer@VCComponent@NUISystem@@@@PAVCComponent@5@PAVCManager@5@PAVCViewport@5@AAV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@M22K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C47D5, 1901 bytes, thiscall `ret 2Ch`, no EH frame; biased frame (`lea ebp,[esp-4Ch] ; sub esp,0BCh`):
//   optimize("s",on), as the console twin 0x005C3E91.
// Identity: Ego_r.pdb / FableWin.pdb ?FinalConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAE... (private; Ego_r donor 0x0062814E,
//   FableWin 0x023956BE); caller: the landed ConstructWeaponItemEntriesPC 0x005C8176 (two calls, the second with the entry offset).
// Callees: as 0x005C3E91 (RefreshActiveWeaponData 0x005C30D3, the expanded PeekTC<CTCHero>, CreateMenuEntryComponent 0x00428494 /
//   CreateComponent 0x0041DB1D, IS_THING_ALIVE 0x004CC340, GetPItem 0x00A01B50, CTCInventoryItem::GetEngineGraphic(long) 0x005D96A0,
//   the CAction / CActionParam* builders, CAction::AddParam(CActionParam*, CCountedPointer<CAction>&) 0x0053FDE0) plus
//   CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CWeaponDef> 0x0042B1A6,
//   CTCWeapon::IsMeleeWeaponClass 0x005DA510, ConstructWieldEntryPC 0x005C3444, CCountedPointer<CComponent>::operator= 0x00429C58;
//   virtual CComponent slot 3 FindChild(CCharString) +0x0C, and the CList / CSprite / CMenuEntry slots of 0x005C3E91.
// Data: "PC_UI_FRAME" 0x0124EFA8, "PC_MENU_ENTRY_BRANCH_TEMPLATE" 0x01236EE4, L"PC_MODEL" 0x0125012C, L"INVALID NAME" 0x0123029C.
// Shape: the def lookups are the same-TU template bodies; the wield entry is rebuilt per item in an if/else of two calls (retail pushes the
//   shared arguments once, then `push 1` / `push edi`); the parent's PC_UI_FRAME is looked up once before the loop (for the wield entry)
//   and again per item (the frame parameter of the mesh, description and name actions); otherwise the console body (implicit name /
//   template conversions, def index compared on the left, non-POD CEngineGraphic). VC7.1 keeps the def index in the dead offset argument
//   slot and offset + i in a local.
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// CActionParam ??_G copies (DEF49, R48-3): the FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27 opt-in(s) define the derived dtor inline, as retail's
//   deleting destructors expand it (one CActionParam vftable store; 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD); this row's own code is unchanged.
// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.
#include "../src/compiled/00/5c/CTCInventoryWeapons_FinalConstructWeaponItemEntries_005c3e91.cpp"
