# DEF4: runs gps_hp + showwarning, batches b1-b3 (7 rows) (2026-12-06, Account A)

**Header:** engine/CTCInventoryTrade.h `_SHOWWARNINGIFNEEDED` (DEF2's add-only opt-in, unchanged at HEAD since DEF4's base dc8e58e686);
72 landed includers PASS (MATCH 7, RELOCATION_MATCH 65).

- **gps_hp** (RN-DEF3-3): 0x005E41E0 ~CTCQuestCompletionUI and 0x00625A20 ~CTCQuickAccessMenu reference 0x013B8A98 as the protected 1V
  GPreviousSelected; spelling only, strict HEADER_POLICY before and after, pk identical to HEAD (3 NEQ each, none leaf-referenced, none gained).
  HAND: the public 2V line rewitnessed 0x005E41E0 -> 0x0053A0A1 (its last emitter). Tracker 0 moves.
- **showwarning** (0x0059DABB, `PRIORITY def5`): `?ShowWarningIfNeeded@CTCInventoryTrade@@QAEXXZ` (the NInventory namespace dropped), DEF3's port with
  `FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` + engine/CVectorMap.h (RN-DEF2-3 answered: leaf-referenced NEQ 1 -> 0); strict
  HEADER_POLICY -> RELOCATION_MATCH, 0 WARN. Tracker exactly the 1 expected move (agree_unverified -> agree_pdb), agree_pdb 33,385.
  **RN-DEF4-2 (coordinator): pk NF532-4 waived.** The gained pick-any `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (12 bytes, /Os form calling
  bitset::test; NEQ at 0x004118C0, leafref n, reach n) is byte-identical, relocations included, to the copy the landed same-TU objects 0x0059F304
  and 0x00587847 already carry: recompiled by the coordinator, COMDAT sha1 4e6929f22e68 in all three (DEF4: objdump -dr sha1 65f301705442,
  `evidence/hastc_identity.txt`). RN-DEF6-1 / RN-DEF3-4 ground: no copy new to the link. (The round-before hold compared against 0x005ACEDA,
  a different-form row; the same-TU rows were the right comparison.)
- **Held: gps_hp_lr** (0x0041E6D3 CManager::Action, 0x00555CF0 CScrollableList::ProcessEvent): **RN-DEF4-1 (coordinator): hold**, like RN-DEF3-1:
  their objects carry 22 and 2 leaf-referenced NEQ copies (identical to HEAD's); RN-W2B-1 holds such a row even for a spelling-only change.

**Batches** (`../2026-12-06_landing_def4_b1`), RELOCATION_MATCH strict, tests passing, pk 0 NEQ:
- b1: 0x0062B3F0 CWorld::EACloseHeroInformationScreen (BEST AFTER showwarning).
- b2: 0x006296B0 EAControlledCreatureDropObject, 0x006297B0 EAControlledCreatureEndThrowObject, 0x0062A7F0 EAControlledCreatureGiveItemToTarget
  (BEH5's CCreatureAction_ThrowGameObject.h / GiveItemToThing `_CTOR`; the out-of-line ~GiveItemToThing 0x00628EE0 compiles to an EQ copy).
- b3: 0x008F5E00 NHitLocationCodelets::HLCDragon, 0x0099D5B0 _HyperlinkParentProc (binds `__imp__SetTextColor@8` 0x0143FC7C, the GDI32 import slot).
- Object check: leaves in the PDB name sets; every external bound, a landed `// Leaf:`, or an import. New bindings 0x0059DABB, 0x0062D890,
  0x0143FC7C; no address gains a second spelling.
