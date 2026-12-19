# CX1_INVDRAW_2: NInventory::CTCInventoryBase::Draw and RenderUIBackdropQuad define their PDB names instead of stand-ins, and all seven inventory-screen callers reach them through the shared inventory headers

CX1 link-first hand kit (group 1, collisions (INVDRAW_1 merged, coordinator ruling (ii) 2026-12-19)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_INVDRAW_2.tsv`, `logs/edits.patch`). Built at 48f8c6e344. Gated at 48f8c6e344: `KIT_CX1_INVDRAW_2_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x005BC4D8 `?Draw@CTCInventoryBase@NInventory@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z` (was `?Hook@T@@QAEXHH@Z`), 0x005BC6D6 `?RenderUIBackdropQuad@CTCInventoryBase@NInventory@@QAEXM@Z` (was `?RenderBackground@CUIBackgroundOwner_005bc6d6@@QAEXM@Z`).

**Headers.** Four guarded add-only opt-ins, off by default, declarations only (no layout or vtable change): FABLE_RETAIL_CTCINVENTORYBASE_DRAW (engine/NInventory_CTCInventoryBase.h, Draw), FABLE_RETAIL_CTCINVENTORYQUESTS_DRAWPREPAREPRIMITIVES (engine/CTCInventoryQuests.h), FABLE_RETAIL_CTCINVENTORYEXPERIENCE_DRAWPREPAREPRIMITIVES (engine/CTCInventoryExperience.h) and FABLE_RETAIL_CTCINVENTORYMAP_DRAWPREPAREPRIMITIVES (engine/CTCInventoryMap.h), each the class's own slot-11 override. CTCInventoryTrade.h (TRADE_DESTRUCTOR_PASS33) and CTCInventory.h (ORIGINAL_COMPLETE_CLASS_PASS22) already declare it.

**Rows.** 0x005BC4D8 was the shared two-int pad `Hook` stand-in; it is now the empty member on the shared class header (MATCH, 3 bytes, `ret 8`). 0x005BC6D6 was the descriptive CUIBackgroundOwner_005bc6d6::RenderBackground; it now defines NInventory::CTCInventoryBase::RenderUIBackdropQuad(float) on the shared header with the same body (double re-push, CUserProfileManager::Get().RenderUIBackground through the UIBACKGROUND opt-in); RELOCATION_MATCH.
**Callers on the shared headers (coordinator ruling (ii), 2026-12-19).** No local NInventory or inventory-screen class model and no cast remain in any of the seven. 0x0061B3C0 includes engine/CTCInventoryQuests.h, 0x0072DAC0 engine/CTCInventoryMagic.h (as INVDRAW_1). The four M139 siblings drop their local CTCBase / CTCInventoryBase / CComponentVector / screen-class models: 0x0059C7C7 on engine/CTCInventoryTrade.h, 0x00581EBD on engine/CTCInventory.h, 0x0056F090 on engine/CTCInventoryExperience.h (that header includes engine/NUISystem_CComponent.h, so the component draw is the shared NUISystem::CUIInterface slot 2 Draw(*info.Engine, 0, 0, 0, 0) on the shared CEnginePrimitivePrepareInfo, the same virtual call), 0x005FAF50 on engine/CTCInventoryMap.h (the NHeroInformationScreens::CBase slot 3 it tests is the shared IsInventoryScreen). 0x0055D5D0 drops its local CTCInventory stand-in and reaches the interface-0x11 component as NInventory::CTCInventoryBase. All RELOCATION_MATCH (0x005FAF50 with its /GS flag); each object differs from HEAD only in the RenderUIBackdropQuad spelling and in the names of the unreferenced inline accessor copies (the local CComponentVector begin / size / operator[] become std::vector<NUISystem::CComponent*> ones, NOADDR; 0x0055D5D0: the inline GetTC instance is GetTC<NInventory::CTCInventoryBase>).
**Pragmas kept.** The three M139 siblings keep `optimize("y", off)` + `optimize("s", on)` and their local fade-settings / front-end manager models (no shared header for those).
**Tests.** 0x005BC6D6's test now links the row object (shared headers, Get / RenderUIBackground stubs) instead of a verbatim copy under the old name; PASS. The other rows' tests are self-contained and unchanged.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x005BC4D8 (`_global::Nop_ret8_005bc4d8` -> `NInventory::CTCInventoryBase::Draw`).

**Link items cleared (2).** 0x005BC4D8 stops defining the shared Hook stand-in and 0x005BC6D6 stops defining a descriptive stand-in; all binders (0x0061B3C0, 0x0072DAC0 for Draw; 0x0055D5D0, 0x0056F090, 0x00581EBD, 0x0059C7C7, 0x005FAF50, 0x0061B3C0 for RenderUIBackdropQuad) bind the PDB spellings.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 005bc4d8 split_unknown -> agree_pdb; 005bc6d6 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NInventory::CTCInventoryBase::Draw and RenderUIBackdropQuad define their PDB names instead of stand-ins, and all seven inventory-screen callers reach them through the shared inventory headers, 9 rows, 2 tracker moves (CX1 kit CX1_INVDRAW_2)`
- Body: `Link-first group 1 (Codex-released; INVDRAW_1 merged into this kit by coordinator ruling (ii)): NInventory::CTCInventoryBase::Draw and ::RenderUIBackdropQuad now define their Ego_r + FableWin names on the shared class header, and every inventory-screen DrawPreparePrimitivesForRendering that calls them is ported onto its own shared class header (guarded add-only declaration opt-ins where the header lacked the slot-11 override), so no caller keeps a local model or the old spellings. Built at 48f8c6e344: 2 moves expected (split_unknown -> agree_pdb).`
